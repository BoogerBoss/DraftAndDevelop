# Player capsules + #184 sim/Unreal build log

The running log for proposals/player-capsules.md (Rob 2026-12-09: build it; no stopping until after the final tuning;
every question waits for the end). Branch capsules/build, worktree .claude/worktrees/capsules, off uniform/c-tailored
14a3051. A commit per step on this branch only.

## Decisions made while building (for Rob's review at the end)

- **The pure renames wait for the end** (#184 sim items 7, 14, 38, 46, 64's rename, 71). The card's keys are
  generated from data/players/ratings.json (management's), and management's `sim_team.h` fills the sim's fields by
  name, so renaming sim fields alone would break the management build. They're done last, together with the
  management session. Every item that says a new name reads the old field until then.
- **The ball is spotted from where he went down** (`Body::fell_at`, `spot()`): his body slides on (Part 2), the ball
  doesn't. A carrier down untouched and touched later is spotted where he lies when touched (he can slide first).
  Sacks and returns use the same spot.
- **Touching a man on the ground** (down by contact) measures to any part of his lying body (his capsule), at the one
  contact size.
- **Today's circles already differ by kind**: 0.33 m skill players, 0.35 QB, **0.4 linemen**. With the one 0.35
  contact size, a lineman's sack and tackle reach is about 2 in shorter than before and a skill player's about an
  inch longer (for the tuning report). The width step (×1.1 linemen) starts from these.
- **A correction to what I told Rob 2026-12-09:** the ragdoll's push already takes the sim's fall_vel (the hit's
  momentum) as its direction, up to about 10 mph; the "on his spot" look comes mostly from the game freezing him and
  the picture's carry. Part 6 still reworks it.
- **Body sizes travel as inches with the group's average** (#184 item 1): each player's card carries height, arm
  length, its group's average arm, and shoulders, -1 when not sent. Unsent, he's his kind's average and every reach
  "over the average" is zero, so nothing moves until management sends them.

## Shared files with other sessions (review 3, item 2)

- Management session (worktree topics-1-2, branch mgmt/group9-10): asked 2026-12-09 to own `mgmt/` and `sim_team.h`;
  this work touches only `sim/` and `unreal/`. Reply: (waiting).
- Tweaks and fixes (works in E:\football itself): asked which sim files F1, F5 and F6 change and where they're
  committed; merged in when they land. Reply: (waiting).

## Steps

| Step | What | Commit | Snapshot (`tune --game 20`) |
|---|---|---|---|
| 0 | Baseline (uniform/c-tailored 14a3051): quick tests 349 pass | - | capsules-snap/step0.txt: 23.5 pts, 4.09 ypc, 1.40 sacks, 66.2% comp |
| 1 | #184 item 1 (sizes on the card, unsent = averages); capsules: tilt, lying flat, the slide with the hit's momentum, spot from where he went down, capsule bumping, one contact size (9 checks), touching any part of a lying carrier | (this step) | step1.txt: 19.6 pts, 3.84 ypc, 1.40 sacks, 69.6% comp (20 games: noisy) |

## Tests marked "re-check at final tuning"

(none yet; two rule tests updated to the new rule in step 1: test_world "a fall keeps the momentum..." (he now slides)
and test_contact's grounded dive spot (where he lies when touched))

## Questions for Rob (at the end)

(none yet)

## #184 items, by number

- **Sim 1** built, step 1 (`BodySize` on SkillRatings, QbRatings, LinemanRatings; `apply_body_size`). Management
  fills it (its own item); unsent = averages.
