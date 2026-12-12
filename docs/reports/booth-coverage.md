# Booth coverage and vocabulary (booth plan 2b)

Logs: season6.jsonl; 224 games. Target spacing between hearing the same variant: 3 games (Rob 2026-12-11: 3 by default; --spacing sets it); hot: an optional line more than 2 times a game. Every rule's row is in `booth-coverage.csv` (sortable).

1007 rules, 3290 variants (3.3 a rule).

| Status | Rules |
| --- | --- |
| live | 912 |
| shadowed | 51 |
| blocked | 0 |
| dead | 37 |
| dormant | 7 |

**Hot:** 14: `bd.cov.soft` (3.393/game), `verdict.who.again` (3.04/game), `tally.score` (6.205/game), `tally.qb` (4.58/game), `tally.drive` (4.54/game), `pers.heavy` (4.451/game), `injup.back` (3.741/game), `tally.rush` (3.388/game), `tally.catch` (3.232/game), `inj.down.contact.away` (3.103/game), `tally.tackles` (2.603/game), `injup.out.sub` (2.527/game), `bd.run.scheme.big` (2.473/game), `an.contested` (2.165/game)

**Tie-heavy:** 84: `pre.second.behind.after_spot` (2.795/game), `call.pass.incomplete.pressured` (2.308/game), `call.pass.short.yac` (2.286/game), `pre.two_minute` (2.214/game), `call.run.bounce` (2.027/game), `call.pass.screen.route` (1.933/game), `res.first.goal` (1.746/game), `call.pass.missed` (1.629/game), `flag.seen.downfield.who` (1.469/game), `call.pass.quick_side` (1.451/game), `pre.second.behind` (1.335/game), `flag.seen.downfield.target` (1.286/game), `call.pass.dropped` (1.143/game), `call.pass.medium` (0.996/game), `more.qb.day.blitzed` (0.799/game), `pre.red_zone` (0.75/game), `call.pass.pa` (0.723/game), `call.pass.pressured` (0.679/game), `call.pass.short_of_line` (0.634/game), `an.blitz.beaten` (0.482/game), `pre.first.long.cost` (0.411/game), `seg.q3.follow.pass` (0.402/game), `call.pass.dropped.third` (0.393/game), `pre.blowout` (0.393/game), `call.run.stuffed.goal` (0.384/game), `call.sack.unblocked` (0.362/game), `seg.q3.follow.rec` (0.362/game), `an.third.stop.punt` (0.357/game), `seg.q1.follow.rush` (0.353/game), `seg.half.rec` (0.344/game)

**Padded:** 242 rules have a condition that held in more than 95% of evaluations.

**Writing worklist:** 4 rules need 7 more variants for a 3-game spacing. Top 25:

| Rule | Said a game | Variants | Needed | Median repeat gap (games) |
| --- | --- | --- | --- | --- |
| `bd.cov.soft` | 3.393 | 7 | 3 | 2 |
| `verdict.who.again` | 3.04 | 7 | 2 | 2.0 |
| `more.first.drive` | 1.54 | 4 | 1 | 2 |
| `verdict.hold.run.who` | 0.835 | 2 | 1 | 2 |

**Optional events gone silent** (no line said, by reason):

| Event | Raised | none fit | resting | chance | worn | angle repeat |
| --- | --- | --- | --- | --- | --- | --- |
| Read | 23932 | 21721 | 0 | 1582 | 0 | 0 |
| Personnel | 17557 | 9382 | 0 | 6176 | 0 | 0 |
| Analyst | 22367 | 7150 | 9 | 3081 | 32 | 0 |
| AnalystMore | 11891 | 8180 | 0 | 1123 | 5 | 0 |
| ClockNote | 5042 | 3592 | 0 | 558 | 0 | 0 |
| Tally | 8729 | 2830 | 0 | 355 | 0 | 0 |
| Result | 27028 | 2897 | 0 | 0 | 0 | 0 |
| KickDecision | 2590 | 2452 | 0 | 0 | 0 | 0 |
| Story | 4165 | 1138 | 6 | 0 | 0 | 0 |
| Interview | 1540 | 676 | 0 | 246 | 0 | 0 |
| KickFollow | 1112 | 464 | 0 | 115 | 0 | 0 |
| StoryFollow | 1101 | 415 | 0 | 147 | 0 | 0 |
| Angle | 2310 | 165 | 6 | 185 | 2 | 7 |
| KickSetup | 750 | 193 | 0 | 167 | 0 | 0 |
| Momentum | 1080 | 190 | 0 | 123 | 0 | 0 |
| SegmentStats | 672 | 144 | 0 | 156 | 0 | 0 |
| InjuryUpdateFollow | 723 | 45 | 0 | 200 | 0 | 0 |
| CoachInterview | 448 | 205 | 0 | 0 | 0 | 0 |
| OpenStakes | 224 | 149 | 0 | 0 | 0 | 0 |
| Note | 1247 | 132 | 0 | 0 | 0 | 0 |
| TimeoutFollow | 355 | 8 | 0 | 121 | 0 | 0 |
| NoteFollow | 249 | 0 | 0 | 126 | 0 | 0 |
| Decision | 605 | 15 | 0 | 93 | 0 | 0 |
| Verdict | 2186 | 16 | 0 | 63 | 22 | 0 |
| SegmentFollow | 1205 | 100 | 0 | 0 | 0 | 0 |
| PenaltyVerdict | 243 | 62 | 0 | 2 | 0 | 0 |
| TimeoutsLeft | 207 | 0 | 0 | 59 | 0 | 0 |
| InjuryFollow | 39 | 8 | 0 | 14 | 0 | 0 |
| MomentumFollow | 30 | 0 | 0 | 11 | 0 | 0 |
| FlagResult | 2292 | 6 | 0 | 0 | 0 | 0 |
| Sifted | 257 | 0 | 0 | 0 | 0 | 3 |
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
| 56-records.json | 28 | 1 | 0 | 0 | 0 |
| 56-stories.json | 50 | 9 | 0 | 9 | 0 |
| 57-numbers.json | 33 | 0 | 0 | 0 | 0 |
| 58-roster.json | 26 | 1 | 0 | 3 | 0 |
| 59-league.json | 67 | 4 | 0 | 4 | 3 |
| 60-kicks.json | 58 | 8 | 0 | 5 | 0 |
| 70-flags-segments.json | 56 | 9 | 0 | 5 | 0 |
| 72-referee.json | 35 | 8 | 0 | 0 | 0 |
| 74-game-management.json | 36 | 1 | 0 | 2 | 1 |
| 76-reads-callbacks.json | 17 | 1 | 0 | 0 | 0 |
| 77-payoffs.json | 12 | 1 | 0 | 1 | 0 |
| 78-injuries.json | 25 | 1 | 0 | 1 | 0 |
| 79-momentum.json | 10 | 0 | 0 | 0 | 0 |
| 80-interviews.json | 19 | 0 | 0 | 1 | 1 |
