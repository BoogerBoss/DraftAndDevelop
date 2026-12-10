# #184 Ratings audit: handoff

Rob 2026-12-05. Start this in a new session. The backlog entry is 00-systems.md #184.

## The goal
**Changed (Rob 2026-12-05):** no longer only an audit. Each entry gets an official definition, standard and rulings
in the Person Bible (`docs/design/person-bible.md`), by its four-step process: gather (not shown to Rob), propose, Rob reviews and
tweaks, write the final ruling. Code changes are collected in `184-code-changes.md` and sent in one update at the end
(Rob 2026-12-06). The text below is the original brief.

Go through every rating one by one and check that the game uses it the way the design defines it. Rob judges each
finding.

## How it runs
1. Show Rob the rating groups (below). Rob picks a group to start with. Do nothing until he picks.
2. For each rating in that group, review how it is implemented on both sides:
   - **Management side:** generation, progression and aging, scouting and fog, overalls and role grades, contracts
     and value, the AI's roster decisions. Code: `sim/` management parts and the management branch work; design:
     `docs/design/02-people.md` 2a, `progression.md`, `00-systems.md` section 3.
   - **3d side (on-field sim):** what the rating drives in play (which calculations read it, how strongly, when). Code:
     `sim/src/*.cpp` (passplay, qbread, routes, the tackle and run code) and anything in `unreal/` that reads ratings
     directly.
3. Report back per rating. For each one, give:
   - the definition, in Rob's words from the design docs
   - where the management side reads it, with file:line
   - where the 3d side reads it, with file:line
   - a verdict: matches, partly, not implemented, or different, with the gap in one line
4. Rob judges each one. Record his decision next to the rating, in the Person Bible (`docs/design/person-bible.md`:
   each entry's Management reads, Sim reads and Audit fields). Fixes go to the session that owns the code, on Rob's
   word there.

## Rules to keep
- **Read only.** This session doesn't change sim or unreal code. Another session owns those files.
- **Commit only what Rob asks.** Commit only your own docs, by path.
- Every rating must be read by the sim or by management, or it's cut (02 2a rule). Flag any rating nothing reads.
- Every person has every rating (#163). Flag anything limited to some positions.
- Hustle isn't ability. Keep it out of role grades and overalls.
- Extreme rating mismatches should dominate. Don't flag a strong effect as too strong.
- No absolute rules on the field. Effects are tendencies, not "never" or "always".
- Rob is often on Remote Control: reply concisely and label questions Q1, Q2.

## The rating groups
Source: 02-people.md "Pass 2, part 2a" and 00-systems.md section 3.

**Visible ratings (0-99)**
1. **Body:** height, weight, arm length, hand size.
2. **Physical:** speed, acceleration, agility, change of direction, balance, strength, jumping reach, stamina,
   toughness, recovery.
3. **Mental:** anticipation, play recognition, scheme discipline, pre-snap, leadership, hustle, coverage recognition.
4. **Passing:** arm strength, short, medium and deep accuracy, throw on the run, throw under pressure, play fake,
   break sack, release speed, pocket presence, progressions.
5. **Ball carrying:** ball security, vision, break tackle, leg drive, stiff arm, and juke (a composite of spin, dead
   leg, jump cut, hurdle, and stop and go).
6. **Receiving:** catching, catch in traffic, spectacular catch, ball tracking, short, medium and deep routes,
   release, hand fighting.
7. **Blocking:** pass block power, technique and footwork; run block power, technique and footwork; lead block,
   blocking in space. The combined pass-block and run-block scores are display only.
8. **Pass rush:** speed rush, power rush, technique rush, get-off.
9. **Run defence:** block shedding, tackling, hit power, pursuit, anchor, double teams.
10. **Coverage:** man, zone, press, coverage footwork, flip hips, pass breakups, interceptions, route squeeze.
11. **Kicking:** kick power, kick accuracy, punt power, punt accuracy, long snap, returns.

**Other parts of the person model (1-20)**

12. **Hidden traits:** learning, adaptability, consistency, concentration, clutch, injury proneness, injury
    severity, healing, penalty proneness, dirtiness.
13. **Personality:** the 9 traits, including resilience and coachability.
14. **Tendencies:** ball hawk, aggression, throws deep, scramble, throw away, willingness, hit or wrap, seeks
    contact, reach for it, fair catch, shoots gaps, goes over the middle, patience, bounce, goes for sack.
15. **Position proficiency and overalls:** proficiency per position, role grades, the overall.

Check the lists against the current code before starting. Ratings added since 2a (for example by #89 or #163) go
into their group.
