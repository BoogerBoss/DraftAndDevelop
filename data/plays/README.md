# The play library (#138)

Every play the offense can call, as data. The sim reads these files (it no longer has plays written in C++); the
management side will read the same library for its stock playbooks (later milestone). Rulebook section 44 says what
the sim does with each field.

| File | What it holds |
|---|---|
| `formations.json` | Formations: where each eligible lines up, and the personnel spots (tight end, second tight end, fullback, wing) |
| `library.json` | The plays: `"pass"` (pass plays, screens) and `"run"` (designed runs) |

JSON with `//` comments, as the rest of `data/`. The sim checks the files when it loads them and stops with a list of
**every** problem (file, play, field, what's wrong). Unknown fields are problems too, so a typo never goes unnoticed.
`tune --playcheck` runs the playbook checker on its own and prints its errors, notes and a summary.

**Plays are named by id.** The sim's code and tests name a play by its `id`, and the checker makes sure each id they name
is here. One exception for now: the play caller still picks pass plays by their place in `"pass"` until it names them by
id (the play-calling work, #97), so the first 13 must stay where they are; add new plays after them.

## Positions and slots

Yards: `x` is depth (negative = behind the line), `y` is across (+ = the offense's left).

Eligibles are named by slot, counted from the play's side: `outside` (#1 there), `slot` (#2 there), `slot_away`,
`outside_away`, `back`. A play's `"align"` says which side that is: `"left"` (the left side; the read may still start on
either side and the routes mirror with it) or `"te"` (the tight end's side; on these plays `slot` is the Y). Read steps
and the read order use the same names, counted from the side the read starts on.

## A pass play

| Field | Meaning |
|---|---|
| `id`, `name` | Unique id (lower case), the name shown in the game |
| `family` | Concept family (tag): verticals, quick, smash, dagger, curl_flat, mesh, option, shot, play_action, boot, screen, outs... |
| `formation` | A formation id from `formations.json` |
| `personnel` | The personnel it's called from (`[]` = any; 10, 11, 12, 13, 21, 22) |
| `align` | `left` or `te` (above) |
| `assignments` | Each eligible's job: `{"route": ...}`, an option route's `"option": [branches]` (#129) - on other routes the drawn options built so far: `"sit"` on a drag, dig or deep dig (sit in the zone window / vs two-high zone) and `"recheck"` on any route (the man / zone recheck against a match call); a decision a play doesn't draw isn't made (audit F6), or a `"block": {"type", "landmark"}`. The line (`LT`, `LG`, `C`, `RG`, `RT`) may carry blocks too |
| `inline_te` | `{"route": ...}`: the route an in-line tight end runs in place of his slot's (11 personnel and up) |
| `drop` | `quick`, `rhythm`, `deep` |
| `read_at` | When the classic QB starts reading (s) |
| `set_time` | When he's set and reads, if not the drop's (s; screens) |
| `play_action` | `{"fake": s, "boot": true/false, "look": ""}`: the run fake's length, a bootleg, the look (#131: hard, soft, boot, naked) |
| `read` | The QB's read: `side` (`look` = his choice by the coverage, `left`, `right`), `side_pref` (`none`, `smash`, `curl_flat`, `verticals`: how he picks it by the shell), `progression` (all five in the classic QB's order), `steps` (below), `checkdown` (up to two), `checkdown_from` (s), `text` (the play art's line) |
| `protection` | A protection call (`slide_left`, `max_right`, ... #136); empty = the call's |
| `motion` | `{"type": shift/jet/orbit/across/return, "who": slot, "snap": set/moving}` (#130) |
| `hot`, `sight` | Slots that are hot or sight routes (#136) |
| `second_play` | `{"play": id, "trigger": ...}`: a two-play call (#130) |
| `tags` | `situations` (any, first_down, short_yardage, third_short, third_medium, third_long, red_zone, goal_line, two_minute, backed_up), `false_keys` (#135: guard_pull, back_flow, line_high_hat, te_block, qb_eyes) |

Routes: go, slant, out, dig, post, corner, curl, hitch, flat, seam, drag, shallow, deep_dig, option, stick_nod,
bubble, stalk (a block: he blocks the man over him), screen and swing (the back's only). Shapes in rulebook 13.

A read step: `type` (high_low, out_in, vertical, seam, lane_dig, iso, progression, go_route - rulebook 14), `key`
(none, flat, curl, hook, mike, cb1, post, safety_s), `key_side` (`read` or `away`), receivers `a` and `b` (two-receiver
types) with `open_a` / `open_b` (s: the earliest throw to each; `open_b` defaults to `open_a`), `commit` (s, default 9:
take the default if the key hasn't said), `close` (s), `default` (a or b), `branch` (`both`, `zone`, `man`).

## A run

`id`, `name`, `family`, `scheme` (inside_zone, outside_zone, dive, power, counter, trap), `hole` (yards across, + left),
`mesh` (s: when the handoff can happen), `weight` (its share of run calls), `formation`, `personnel`, and the optional
fields above (assignments, protection, motion, hot, sight, second_play, tags). The line and backs block by the scheme's
rules (rulebook 17) unless a play gives them blocks.

## Empty for now

Today's 24 plays are the sim's old C++ tables, ported exactly. They leave empty what the sim doesn't play yet: motion,
play-action looks, protection calls, hot and sight routes, second plays, situation and false-key tags, option branches
and the line's blocks. The milestones that add those behaviours (#129-#136) fill them, and the stock playbooks (about
100 plays per offensive scheme) come after.
