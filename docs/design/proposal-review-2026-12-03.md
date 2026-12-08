# Proposal review, 2026-12-03

_Rob asked for a read of every proposal, using nothing outside docs/design/proposals/: inconsistencies, wording to
update, items not fleshed out, and the state of the backend design. Seven reviewers each read a block of files in
full (134 files). Every finding cites file:line. A sample of the High findings was re-checked by hand (#108 finding
space, #20 cash floor, #15 winning weight, #12 pins, #32 "good day", #125 "Fair", #135 Q4, the index's #4 "deferred");
all held. Nothing in the proposals has been changed by this review, except that #138 and #139 were parked first._

## Fixes applied 2026-12-03 (Rob: "Fix 1. And 2.")
Patterns 1 and 2 were fixed in 44 proposal files: bodies, soak checks and build notes now say what Rob's answers
decided, and older files carry the later decisions (or a "Superseded by #N" note). Each changed file's status line
ends "body updated to the answers 2026-12-03 (proposal review)". Patterns 4 and 5 went to the backlog as re-review
items #150–#162 (00-systems.md). Patterns 3, 6, 7 and 8 are untouched.

Details the answers didn't settle are marked _Open_ in place:
- **#12:** what "forces a review" is and what happens if it's ignored; whether "Propose, I approve" may overwrite Set;
  the in-game second chart (how many, switching back); the full refresh and Locked; old saves' overrides.
- **#14:** AI teams' game-day lean or openness; the model report (refreshed Q5); every team starts with a director?;
  the #72 analytics line with no director; Hard difficulty (with #51).
- **#15:** which area each goal's points go to; the swap odds and refusal cost; the meeting cap with area meetings.
- **#24:** cut points to the 13 letters (1–20 and 0–100); letter-share soak targets; own staff potential band width;
  other teams' proficiency as a letter or a number (also #26).
- **#23:** AI rebrands in v1 and who writes the name pool; a new stadium in the same city keeps its name?
- **#6:** does the cool-off lower a higher-tier break's odds?
- **#37:** where the personality type sits on the card; target shares for the seven new types.
- **#95:** size of the defence's run ↔ pass lean; players' coach-tendency sizes (T7).
- **#3:** confirm Q6 (Scheme guru ×1.2); the §6 trait has no owner while #35 is parked.
- **#108:** finding space replaced by coverage recognition; Rob to confirm the Slot (loses a weight-5) and H-back weights.
- **#112:** is "under 75" a hard cut or a scaled chance?
- **#129:** Corner read: which shell flattens and which pushes, and the depths; Dig read against one-high.
- **#63:** how Wary or Hostile GMs are less reliable now nobody plants.
- **#40:** can a player still refuse with "I just signed"?
- **#71:** which tab holds the source track record for GMs, agents and scouts.
- **#78:** the rich vs poor market soak share ("3 of 6" no longer fits).

New clash found while fixing: #37 (Rob's answer) renames Locker-room cancer → **Me first**; #70 says "Locker-room
cancer stays".

## Clashes settled (pattern 6)
1. **Band narrowing:** 0.2 a week (#25), Rob 2026-12-03; #28 updated, its old shapes marked superseded. #36 checked: it leaves own-player bands to #25.
2. **Cap known ahead (#17):** Rob's Q1 already decided it (December range, exact on cap day); Principle 3, the floor line and the AI section now match.
3. **#57:** point 4 and the soak line follow Rob's answers; acceleration centres follow the 10-yard split's scale (Rob 2026-12-03): QB 79, RB 87, FB 77, TE 82, DL 73, Edge 80, S 88. The sim session needs the new centres.
4. **#69 pick-market gap vs #51:** #51 cleared to a header to be scoped (difficulty comes last); the gap is a fixed tuning value in #69 and #85 until then.
5. **#125 Hold steady:** keeps the plan with the small win-now lean; a GM who declares a rebuild drops the lean.
6. **#135 Q4 aggression:** the tendency, setting when he commits downhill (#98's meaning); play recognition sets how far he goes; scheme discipline the sideways bite.
7. **Voice weights:** deliberate (Rob): #87's 4 · 2 · 1.5 · 1 for morale and buy-in, #8's 4 · 2 · 1 · 0 for personality drift; both files now say so.
8. **Me first:** #37 rules (Rob 2026-12-03); #70's personality row takes #37's 18 types plus Balanced, coach personality follows #37 Q4.

All eight pattern 6 clashes settled 2026-12-03.

## Build order fixed (pattern 7, part)
00-implementation-order.md now carries every item's status from its own file: #4 approved (not deferred); #36 (group 4), #94 (6b), #95 (8) and #89 (11b) added; #67 and #77 struck as folded into #16; #29 shown as replaced by #49 B7; #56 shown once (group 13); dates on groups 1–5, 7, 8, 9, 10b, 11b; #22, #30, #32 and #33 marked "no approval recorded" pointing to #150. #92 and #86 keep their places in the order; their headers now say so. Still open in pattern 7: 00-consistency-review.md.

## Soak register fixed (pattern 7, part)
43 sections (163 checks) added as "not audited"; stale and loosened targets fixed; targets changed today re-checked. Two small clashes settled by Rob: head coach firings 4–8 a season (#13; #115 updated); one scheme family above half the league for up to about 10 seasons (#123; #18 updated). #98's old rates point to the calibration card.

## Totals
| Block | Files | High | Medium | Low |
|---|---|---|---|---|
| 1 | 00 index, #2–#10, group 7 | 2 | 17 | 10 (+ ~12 index/status mismatches) |
| 2 | #11–#20 | 8 | 24 | 18 |
| 3 | #20 register–#30 | 5 | 18 | 20 |
| 4 | #31–#45 | 3 | 17 | 16 |
| 5 | #45 notes–#81 | 5 | 19 | 17 |
| 6 | #82–#112 | 5 | 27 | 16 |
| 7 | #113–#148, BRIEF | 4 | 15 | 17 |
| **All** | **134** | **32** | **137** | **114** |

## The patterns (most findings are one of these)
1. **Answers recorded, body not rewritten.** Rob's answers sit at the bottom, but the design text, soak checks and
   build notes above still describe the old version. Worst: #14 (analysts, G and P, the policy: all dropped), #15
   (Winning 0.35 and the worst-area rule, against Rob's ~0.55 and "dropped"), #12 (Locked/Set against "staff never
   undo", the injury rule, the 4th-quarter trigger), #6 (Refresh E3/E5/E6), #24 (letters and names), #63 (planting and
   testing still built), #37 (rejected renames), #129 (Q5 corner and dig), #130 (Q1 on hold), #112 (Q4 bust rule).
2. **Later decisions never carried back.** No "superseded" note in the older file:
   - finding space → coverage recognition (#89) still in #108's weights and #89's own brief;
   - injury-report bending dropped (#94) but still in #82 and #10;
   - #36's letters for others still described in #25, #24, #26, #30;
   - #137's continuous drift against #74 A4 and #133;
   - #70's one play style against #74's tendency style label;
   - #63's no-planting against #42 and #10;
   - #17's removed cash floor still a FAIL in #20;
   - #141/#143 rates still stated in #131, #135, #138, #139, #115;
   - #60 (dropped) and #61 (approved) still "later" in #40.
3. **Wording off the #24 ladders.** "Fair" (#125), "Excellent / Poor" chemistry (#87), fatigue "Fine" vs "Normal"
   (#24 vs #32), agent ties (#9 vs #42 vs #24), "a slight / some / good chance" (#49), likelihood words in #88,
   facility levels shown as numbers (#78 vs #24), tendencies drawn as bars with arrows (#133, #137 vs #24 and #74).
4. **Unapproved files treated as settled.** #22, #30, #32 and #33 never say approved; others build on them. #31 (built)
   waits on lapse multipliers #32 never defines; #32's "a good day +1" breaks #31's take-away-only game form.
5. **Thin areas** (approved but missing what a build needs):
   - #78's ~33 sub-facilities: no effects, costs or disruption rule;
   - #7's new commitments: no "kept" rule or deadline;
   - #12's "forces a review";
   - #16 your salary, and reputation cut points;
   - #97 thresholds and #109's new terms: no sizes;
   - #140's option scheme and "running rating";
   - #128's weight limits;
   - #22 intensity numbers;
   - #49 scouting-staff cap "TBD";
   - #38's college stats: no owner;
   - #34: slot to position values;
   - #45 role terms: no on-field meaning.
6. **Cross-file numbers that disagree.**
   - Band-narrowing shrink: 0.3 (#28) vs 0.2 (#25).
   - Year-1 firing: "any year" (#15) vs soak "0" and #16's guaranteed tenure.
   - Cap known a year ahead (#17's own principle against its approved December range).
   - #57 contradicts itself on measurables and centres; its acceleration "typical" values are off its own scale.
   - #69's pick-market gap given to #51 difficulty, which excludes the trade AI.
   - #125 Hold steady: no change, or a win-now lean.
   - #135 Q4 calls aggression a rating (it's a tendency).
   - #8's voice weights vs #87's.
7. **Index and register drift.**
   - 00-implementation-order.md still says #4 is "deferred".
   - #36, #89, #94 and #95 are missing from the order; about ten items have no status.
   - #67 and #77 are listed as open but are folded into #16.
   - 20-soak-register.md skips about 40 approved proposals' soak checks, keeps the stale Rostered 90+ target (20–80,
     now 8–20), and marks some rows ok against looser targets than the proposals set.
   - 00-consistency-review.md reads as current, though much of it is settled.
8. **Parking #138/#139 strands work.**
   - #148 can't proceed without them.
   - #136, #140, #141, #143, #147 and register row 666 name them as the producer.
   - #129, #130, #131, #134 and #135 rely on drawn plays without saying so.
   - #138 says the 3d session wanted it built before #129–#134.

## Backend state (from the proposals alone)
- **131 proposal files:**
  - About 110 approved (2026-11-19 to 12-03).
  - Parked: #35, #37 (said "done with #108"), #51, and now #138 and #139.
  - Dropped or folded: #60, #66, #68, #73.
  - Replaced: #29 by #49, and old #4 by the #4 review.
  - Never approved: #22, #30, #32 and #33.
  - Proposed: #148.
  - #120 is parked by the order but has no file of its own.
  - #122 lives inside #121.
- **Built, as the proposals say:** only #31's sim side (95d0174), #98 (sim 7eb8f29), and #110 steps 1–3 with extras.
  The other files don't record build state; the code is the place to check, which this review didn't do (Rob's rule).
- **By side:**
  - Management: about 65 (staff, owner, career, cap, contracts, trades, FA, scouting, draft, locker room, media,
    finance, facilities, AI GMs).
  - Sim: about 30 (fatigue, injuries, ratings, play-calling, reads, protection, fits, option, special teams,
    momentum).
  - UI: about 15.
  - Data and research: about 12.
  - Process: index, register, wording, BRIEF.
- **Research and data feeds:**
  - #141, #143 and #147: done and approved; the calibration card is in the register.
  - The published-findings pass for #141 is next.
  - #137 needs a research pass before its build.
- **Waiting on Rob:** #148 Q1–Q4; #149 scope; #24 Q7 and Q11–Q21; #14's refreshed Q5; #27 Q6; #3 Q6 (marked both
  used and open); #12's open questions; the final look at #22, #30, #32 and #33; #57's points 8–14.

The full per-file table and every finding (quote, line, fix) follow by block.


---
# Block 1

# Review g1: 00-consistency-review, 00-implementation-order, #2, #3, #4 (both), #5, #6, #7, group 7 overview, #8, #9, #10

### Findings

#### High

**H1. #6's older sections still state rules the Refresh overrode, with no inline marks.** 06-locker-room-escalation.md
- :103 "a team gets **at most one every 2 weeks**" and :210 "good events have their own team cap", but E3 (:19) says no team cap.
- :134 "**Minimum gap:** the same player can't break again ... for 3 / 6 / 10 weeks", but E3 (:21) makes it a cool-off in odds.
- :156-158 fixed "15 %" / "35 %" thresholds, but E3 (:23) makes them weekly odds.
- :180 "3. Into the season _(rules setting, off by default)_", :256 "stage 3 (≈ 0 with the setting off)", but E6 (:37) says "odds, not a setting".
- :179 "breaking it costs credibility as today (03 R2) — see Q5" and :203-204 "can't coexist with Franchise player, Cornerstone or Not for sale ... a broken tag", but E5 (:32) says there are no public tags and no cost.
- Problem: someone building from §1–§5 builds caps, a gap, a setting and tag costs that the approved design removed.
- Fix: strike through or add inline "(E3/E5/E6)" notes, or rewrite §1–§5 to match the Refresh.

**H2. #7's revised commitments have no rules, and dropped tags are still in the design.** 07-conditional-promises.md
- R3 (:22-23) adds "Start next season · Start when X leaves". The §1 table (:127-136) gives no "kept when", window or deadline for either. "Start when X leaves" also has no rule for when X stays, is cut, or retires.
- §1 still lists "**Tag** | He gets a named tag (e.g. Day 1 starter)" (:135). §6 (:204-206) still says "Tags stay unconditional ... a conditional promise can promise a tag". R2 (:13-20) dropped those tags.
- Fix: add rows for the two new commitments; delete the Tag commitment and §6, or mark them as replaced by R1/R2.

#### Medium

**M1. 00-implementation-order.md disagrees with the proposals' own Status lines.** See the full list under "Index vs Status lines" below. The worst ones:
- the #4 row (:15) still says "deferred";
- #67 and #77 are listed as open items, but they were folded into #16;
- #92 and #86 are in different groups than their own headers say;
- #36, #89, #94 and #95 are approved but missing from the index.

**M2. 00-consistency-review.md reads as current, but many of its rows have been settled or overridden.**
- :4 "Nothing here is current until Rob approves the proposals" (they are all approved now).
- Row 27 (:41) says "player–coach ties later (after v1)", but #13 S3 now gives them sources.
- Row 32 (:46) tag exceptions are void per #6 E5 / #7 R1.
- Rows 22, 34 and 36 depend on #29, which #49 B7 replaced.
- Row 20 is about #4's old Strongly/Leans words (#4 is superseded).
- Fix: add a status line ("historical record, 2026-11-18; later proposals override") or a "now" column.

**M3. #4 review: the approved text still describes the new tendencies that Q1 dropped.** 04-tendencies-review.md
- :81 "New tendencies appear on the player page"
- :85 "Tendency work's list gains the new tendencies"
- :89-91 soak checks for "keeps it", "slides", "jumps the count", "plays to the whistle"
- :96-97 "the rulebook's penalty rates (new flags)"
- Fix: delete these lines or strike them through, as was done for Q1 and Q2.

**M4. Approved #4 answers were not carried into #95 and #8.**
- #4 Q3 (04-tendencies-review.md:54, :114 "Q3 yes") makes coach tendencies drift continuously. 95-coaching-style.md:60 still says "T3. Drift (as #74 A4, capped ±1 a season)" and :117 "±1 a season at most", with no superseded note.
- #4 Q7 (mentors pull toward their own tendencies, :77) is missing from 08-mentoring.md. #8 only covers ratings and personality.
- Fix: add a note to #95 T3 and an M12 to #8.

**M5. The group 7 overview contradicts #5, and its status is stale.** group7-locker-room-overview.md
- :30 "a few never fade" contradicts 05-player-relationships.md:30 "Nothing is permanent" (Rob 2026-11-23). #87 settles only chemistry, buy-in, voices and the Room, so this line is not covered by the override.
- :3 still says "overview for Rob's review". Its Q1–Q6 (:130-138) have no recorded answers, although every group 7 item it planned is approved.
- :112-117 "old proposal" / "backlog" are stale for #6, #7, #8, #63, #55 and #56.
- :48 uses the "Others tier", which is now Low sway.
- :75 says "atmosphere", which is now the Room.

**M6. #8's question labels do not match its own Questions list.** 08-mentoring.md
- :67-69 "leadership growth inside the ×1.1 (4) yes; cross-room ... (5) yes; the double practice tick (6) yes; scheme learning (7) **no**".
- In Questions, Q4 (:253) is "raise the mentor's leadership? ... no", Q5 is the Veteran leader tag, Q6 is scheme learning, and Q7 is cross-room.
- The answers recorded by number therefore point at different questions. Fix: relabel the answers to the Q numbers.

**M7. #8 voice weights differ from #87.**
- 08-mentoring.md:59 "Team leaders 4× · Locker room voices 2× · Core players 1× · Low sway 0".
- 87-room-measures.md:118 "4× · 2× · 1.5× · 1×". #6 E1 (:9) also uses 4 · 2 · 1.5 · 1.
- If the difference is meant for room drift, say so. If not, align the numbers.

**M8. #8 still runs on the Veteran leader tag that M4 removed.**
- M4 (:20) says "The Veteran leader tag is gone".
- It is still used at :185 (mood "or the Veteran leader tag"), :188 (tag promise kept), :219 "the AI's Veteran leader tag (existing) points to its preferred mentor", :228, and :244 (build note "read the `mentor` promise from tags.json").
- The AI's mentor pick has no rule to replace it. Fix: give the AI pick its own rule (for example, the highest standing × fit), and mark the tag lines as void.

**M9. #3's game-day modifier order was not updated after Q10 was approved.**
- 03-scheme-knowledge.md:105-106 "true rating → × position proficiency (#26) → scheme offset → rust (04 T2) → morale (05 L2)".
- Q10 (:269-271, approved at :243) adds "→ consistency (#31) → in-game energy (#32)".
- Fix: update §3.

**M10. #3 Q6 is both used and listed as open.** 03-scheme-knowledge.md
- :3 and :245 "Q6 TBD in backlog #35 (player and prospect traits)".
- Q6 (:261) is actually Scheme guru, a coach trait, and §4 already uses it (:127 "×1.2 (question 6)").
- The TBD that actually belongs to #35 is the unnamed "13 on arrival" prospect trait (:161). #35 is parked (35-traits-review.md:3), so that item has nobody working on it.
- Fix: mark Q6 as approved, and point the #35 dependency at the §6 trait.

**M11. #9 relies on prospect ideas that #2's rework removed.** 09-ai-valuation.md
- :24 "scouted profile and curve hints"
- :89 "Profile and curve hints ... 'frame to add strength' ... 'late riser'"
- :90 "the development label"
- :411 "#2 ...: profiles, curves and scout-note hints are its outputs"
- #2 (02-draft-classes.md:58-62, :68, :134) has no profiles, curves or labels: it has dials, settled weight and scout lines.
- Fix: reword these to read #2's scout lines, timing reads and settled weight.

**M12. #9's agent relationship words differ from #42's.**
- 09-ai-valuation.md:308 "agent's relationship with your front office (High / Low on #24's attitude ladder)" and :473 Q12.
- #42 (42-agents-as-people.md:70) and #5 (:10-11) use "Hostile · Wary · Neutral · Good · Close".
- Fix: use #42's words (for example, ±1 round at Close / Hostile).

**M13. #10 still contains the injury-report bending that was dropped.** 10-league-moves-news.md
- :3 status "injury-report bending odds and a relationship cost when caught"
- :131-133 "AI teams bend their reports"
- :140-142 the "cost of being caught" bullet is not struck through, although :134-135 says both bullets are kept for reference only
- :273 soak check "Injury-report bends ~10 %"
- :297 Q5 "bent reports included"
- Fix: strike all of these, as was done for :136.

**M14. #10's rumours contradict #63.**
- 10-league-moves-news.md:219 "Some rumours are stale or planted (02 E4 ...)" and :22-23 "planted, and calling the team tests one".
- 63-rumours.md:3 "Q4 no (no testing ...); Q5 no (no planting by anyone: only real leaks)".
- Fix: add a superseded note pointing to #63.

**M15. Several #7 answers are recorded as "Approved." without saying what was chosen.** 07-conditional-promises.md
- :277-278 Q8 (true grade or the shown grade for promise conditions) and :279-281 Q9 (which progress-word set).
- The build needs the chosen option, which can't be told from the proposals. The consistency review (row 4) recommended the shown grade; row 14 recommended On track · Behind · Met · Missed.
- Q3 (:262) has no approval mark at all.
- Fix: write out each answer.

**M16. #6's open causes list has no owner.**
- 06-locker-room-escalation.md:3 "**the causes list in section 3 needs more scoping**: more kinds of cause to design".
- No backlog number, owner or date is given. Fix: give it a backlog item.

**M17. #8 cites a rating no proposal defines.**
- 08-mentoring.md:38 "the read comes from the coaches' **Character** rating" (also :64).
- In the proposals, Character exists only as a scouting track and judging skill (36-scouting-reveals.md:55). Whether coaches have a Character rating can't be told from the proposals.
- Fix: name the actual staff rating, or add one in #13.

#### Low

- **L1.** 05-player-relationships.md:102 "(instead of −40 forever)" contradicts "Nothing is permanent". :7 "Not current until approved" is stale (the item is approved). :209 says "#13 (staff loop) use this model when designed", but #13 is approved (S3).
- **L2.** 07-conditional-promises.md:
  - :50-51 "R8. Unchanged from below:" is followed by nothing.
  - :64-66 is an orphan fragment (" commitment + condition + window + deadline; ...").
  - :275 is an orphan line ("already carry the drama ...").
  - :69-73 "To design here:" is already designed in R4.
  - The Questions are numbered 1–5, 11–13, then 6–10.
  - :47 "exit interviews" should be "End-of-season interview" (#88 rename).
  - :220 "At risk" FYI is not in the status set (:156).
- **L3.** 03-scheme-knowledge.md:
  - :161-162 is a broken sentence ("The **An unnamed trait ...").
  - :265 Q8 "System product high in one" is stale.
  - :263 Q7 "(×0.72–1.0)" contradicts the formula, which rises to ×1.05 at 20 (:108).
  - :205 "until #24 sets one standard" (#24 was approved 2026-11-20).
  - :11 "09 6g says 'Novice → Expert'" (the consistency review says 09 now reads Unfamiliar).
  - :12 "about 1.5× faster" vs :121 "about 1.6×".
  - :173 "See question 5" (answered).
- **L4.** 08-mentoring.md:
  - :5 "if approved" is stale.
  - The §4b per-season cap (:176-177, ±1.0/0.6/0.3/0.1) and Q3 (:251) conflict with the M11 limits (:65, ±1.25 … ±0.05). The Refresh overrides them, but there is no inline mark.
  - :186 "Asked to train his replacement" mood reason vs M9 "no extra reason".
  - The Refresh blocks are ordered M1–M7, M9, M10, M11, M8.
- **L5.** 02-draft-classes.md:
  - :220 "Records and news pick outliers up (#6, #13)": #6 is escalation and #13 is the staff loop; news is #10.
  - :298 says hindsight comes after the 4th pro season, while #76 (76-draft-grades.md:41) locks the grade after the 3rd. Two different hindsight moments; say whether that is intended.
  - :275 says a line library is "needed at implementation", with no owner.
- **L6.** 09-ai-valuation.md:
  - :347 "⚠ Not in 00 §13 (question 1)" (settled).
  - :468 "backlog #52" (#52 was merged into #14).
  - :486 "label review is backlog #44" (labels are #70).
  - :115-116 "Until #34 measures ... `pos` keeps today's market weights" (#34 was approved 2026-11-20).
- **L7.** 10-league-moves-news.md:
  - :218 sentence starts lowercase ("the chance").
  - :271 "public tier below 'starter'" vs §4's public letters (:182).
  - :13 "Player social posts later" (#56 approved).
- **L8.** 06-locker-room-escalation.md:
  - :149, :179 and :185-186 use memory classes ("Defining", "Major", "Minor") and named memories ("Paid him", "Called out", "Granted his wish") that #5's reason table (05:75-92) doesn't list. E1 covers this generally.
  - :234 "philosophy (03 B9)" should now be #44.
  - :258 "atmosphere" should be the Room.
- **L9.** 04-tendencies-review.md:84 "the bar moves", but tendencies are shown as words for your players (:12). :42 "(SD, #144)": #144 is the read-thrown code check, and what SD means can't be told from the proposals.
- **L10.** 00-consistency-review.md:113: the Nemesis patent legal check has no owner or date (it is repeated in 05:164).

#### Index vs Status lines (00-implementation-order.md)
- **:15** #4 "(**deferred 2026-11-19** ...)". The file 04-tendencies-review.md:3 says "**approved 2026-12-03**", and 04-coachable-tendencies.md says "superseded". Line :51 of the index is correct; the row is stale.
- **:20 group 7:**
  - #41 has no status (file: approved 2026-11-24).
  - #63 has no status (file: approved 2026-11-24).
  - #55 has no status (file: approved 2026-11-24).
  - #56 is listed here with no status and again in group 13 as approved 2026-12-01 (file: group 13).
  - group7-locker-room-overview.md:3 still says "for Rob's review".
- **:21 group 8:**
  - #13 has no status (file: approved 2026-11-24).
  - #14 has no status (file: approved 2026-11-25).
  - #16 has no status (file: approved 2026-11-25).
  - #67 and #77 are listed as items, but 16-your-career.md:3 says "#67, #77 and #96 folded" in.
- **:22 group 9:**
  - #15 has no status (file: approved 2026-11-25).
  - #49 has no status (file: approved 2026-11-26).
  - #78 has no status (file: approved 2026-11-26).
  - #29 is shown as "folded in", but the file says "**replaced** by #49 B7".
- **:24 group 10b:**
  - #35 has no status (file: "in progress, parked 2026-11-28").
  - #38, #76 and #57 are shown approved without dates (files: 11-28, 11-29, 11-29).
  - 57-rating-ranges.md:3 says "points 8–14 for Rob's review", so whether those points are approved can't be told.
- **:27 group 11b:**
  - #92 is placed here, but 92-overall-formula-review.md:3 says "Group 13b".
  - #112 and #91 are shown approved without dates (files: 2026-11-30).
- **:29 group 13:** #86 is placed here, but 86-trade-history.md:3 says "Group 13b".
- **:13-17 groups 1–5:** no statuses at all.
  - The files show approved for #28, #31, #19, #26, #27, #3, #2, #21, #25 and #24.
  - #30 says only "reviewed ... and revised", and #22, #32 and #33 say only "revised 2026-11-19 after Rob's review". None of the four says it was approved, and :3 says "nothing in them is current until Rob approves it", so whether they are approved can't be told.
- **Missing from the index:** #36 (approved 2026-11-20), #89 (2026-11-23; named only in :27's "Why here"), #94 (2026-11-24) and #95 (2026-11-26). #96 appears only in #16's status.
- **No proposal file to check against:** #120, #142, #145, #146 and #149.
- **These match:** #138 and #139 (parked 2026-12-03, on purpose), #148 (proposed), #137, #141, #143, #147, #69, #85, all of group 6/6b, #87/#5/#88/#6/#7/#8, group 10, 10c, 11, and the rest of 13b.

### Backend state

| # | Title | Status (file) | Side | Establishes | Open items |
|---|---|---|---|---|---|
| — | 00-consistency-review | review record 2026-11-18 (no status line) | process | 42 cross-proposal resolutions; doc/code fix lists | Many "Q" rows since settled; Nemesis check, research asks with no owner |
| — | 00-implementation-order | index, updated to 2026-12-03 | process | Group build order 1–14 plus side notes; parks #138/#139 | Mismatches above |
| 2 | Draft class and prospect rework | approved 2026-11-19 | management / data | Bottom-up stacked rolls (body, talent, room, per-rating, 4 dials); no types; class measured after; scout lines; readability roll | None stated; scout line library at implementation |
| 3 | Scheme knowledge for players | approved 2026-11-19 | management / sim | 1–20 per scheme, 5 offences + 6 defensive families, similarity, on-field offsets, weekly growth/fade, staff scheme factor | Q6/#35 "TBD" (#35 parked) |
| 4 (old) | Tendencies coaching can shift | superseded 2026-12-03 (was deferred 2026-11-19) | management / sim | History only | — |
| 4 | Tendencies: full evaluation | approved 2026-12-03 | management / sim | No new tendencies; coach tendencies continuous (#137 sizes); opponent read lags; AI tendency work only for mismatches; mentor pull | #95 and #8 not updated |
| 5 | Relationships and memory | approved 2026-11-23 | management | One tie model −100..+100 for everyone; dated reasons with year-by-year fades; cut-while-hurt and settlement; practice fights | Legal check (Nemesis) before build |
| 6 | Locker-room upside and escalation | approved 2026-11-23 | management | Good events, three break tiers with venting, causes/ultimatums, holdout ladder, permission to seek a trade (Refresh E1–E8 overrides) | Causes list "needs more scoping" (no owner) |
| 7 | Promises with conditions | approved 2026-11-23 | management | Commitment + condition + window + deadline; R1–R9 (internal only, no caps, window for starts, costs as reasons, tolerance slope) | New commitments unspecified; Q8/Q9 answers not written |
| — | Group 7 overview | "overview for Rob's review" 2026-11-22; #87 overrides | management / process | Layers, flow, voices' roles, Locker room screen, on-field budget | Q1–Q6 unanswered |
| 8 | Mentoring | approved 2026-11-23 | management | Room groups with dilution, ×1.1 mental × growth factor, personality drift with age limits, room drift, standing multipliers | Tendency pull (#4 Q7) missing; AI mentor pick without tag |
| 9 | AI valuation rules | approved 2026-11-20 | management | 4-season horizon value at a risk quantile, over replacement; marginal team value, star floor, pick slot spread, priced conditions, FA ask decay, negotiation rounds, scale meanings | None stated (analytics merged to #14) |
| 10 | League moves and news | approved 2026-11-20 | management / UI | One AI decision loop (needs → channels by value), reason codes, news on public profile, tiers/rollups, rumours, power rankings | Bend/planting remnants to strike |

---
# Block 2

# Review group 2: #11–#20

### Findings

#### High

**H1. #12 Locked / Set vs the keep rule.** 12:8–10 "Locked (staff never change it, in any mode) or Set (a soft move: delegated staff may overwrite it)… Read 'pin' … as Locked or Set". But 12:85–87 "Staff, delegated or not, never undo a manual choice", 12:118 "In every mode, staff keep your pins", 12:212–213 soak "Pins changed by staff while the player was available | 0". A Set entry breaks all three. Saved charts (12:122 "snapshot of your pins") and snap tags (12:160 "Staff keep it like a pin") never say Locked or Set. Undefined: which modes may overwrite Set (Do it only? Propose?), whether that override is a Suggestion, whether Set survives rollover. **Fix:** rewrite §1–§2 with two rows (Locked, Set) per delegation mode; split the soak check by kind; say what a saved chart and a snap tag store.

**H2. #12 injury rule replaced, body still uses waiting pins.** 12:11–15 "An unavailable player stays in his spot, greyed… everyone below moves up a number… forces a review only when a player leaves the team". Still in the text: §2 row 12:109 "Fill the entry… keep the pin waiting", 12:110 gone player → "Remove the pin; fill Auto | One FYI line" (Rob says this forces a review instead), 12:142, 12:171–172 "then §2 applies", 12:177–178 "waiting for Smith", 12:220 build "unavailable pins kept as waiting". A builder can't tell whether a departure is auto-filled or blocks for review. **Fix:** rewrite §2 and the build notes to Rob's model; define what "forces a review" is (to-do Decision? blocking stop? what happens if ignored before kickoff).

**H3. #12 in-game trigger breaks the sim boundary and the trigger list.** 12:18–20 adds "Up by 21+ in the 4th quarter… the sim must accept a second chart and its condition from management". But 12:132 "Only these three in v1", 12:174 "The sim… never reads pins or triggers", Q4 12:232 "three triggers". **Fix:** add the trigger to §3's table, change §6's boundary line, and define the sim interface (one alternate chart, which conditions, reverting if the lead drops).

**H4. #14 older sections contradict Rob's answers on almost every point, and the build notes follow the old design.** Rob 14:65–67 (one director, no analysts), 14:76–79 (advice always true odds, director only), 14:84–87 (policy dropped; HC uses his own game management and lean), 14:90–92 (quality only changes tidbits). Still in the text: A1 14:15 "0–3 analysts", A3 14:25 "department size", §1 14:280–304 (analyst roles, G and P), §3 14:329–348 (error SD by G, head coach suggests), §6 14:389–401 (openness × G formula, your policy), §6 table 14:407 "director + 2–3 analysts", §7 14:423 "openness 0.6, G 0.6", soak 14:480 "department G = 1 vs none", build 14:486–498 (`CoachingContext` gains "chart blend (openness × G)", "estimate error", "assignments", "G and P", "the policy setting"), Principles 2–3 14:265–269. Can't tell from the proposals whether openness still exists for AI head coaches (A3 still lists "the club's game-day lean, coach hiring openness"). **Fix:** rewrite §1, §3, §5, §6, §7, the soak and build notes to the approved model; decide openness/club lean; drop G and P.

**H5. #15 "Winning cures all" not applied; the principle says the opposite.** Rob 15:100–104: Winning weight "about 0.55 against 0.45", "The worst-area rule is dropped… Overall is the weighted mean". Still in the text: Principle 2 15:210–212 "Winning can't cover… a locker room in revolt"; §1 weights 15:249 "Winning | 0.35"; 15:258–261 cap and worst-area rule; 15:368 "Because of the worst-area rule, a Very low area also triggers it"; 15:383–384; Handbook 15:438 "the worst-area rule"; build 15:484 "upside cap (85), worst-area rule", 15:499 "(weighted mean, cap, worst-area rule)". Refreshed Q1 15:75–76 also still asks for the worst-area rule. **Fix:** rewrite Principle 2, the §1 weights table (new base numbers that sum with Winning > 0.5 after the personality shifts) and remove the rule everywhere.

**H6. Grace period: #15 lets you be fired in year 1; the soak and #16 still protect you.** Rob 15:110 "You can be fired in any year". But soak 15:471 "GMs fired in their first season | 0"; §2 table 15:269–281 (marked replaced only in Rob's answer); 16:258 "'the owner gives at least 2 full seasons' (`minSeasons` = 2) shows as your guaranteed tenure". **Fix:** change the soak target, remove the guaranteed-tenure line from #16 §1 and the `minSeasons` reliance.

**H7. #17 "known a year ahead" vs pro timing.** Rob 17:250 "a December range, the exact cap on cap day in late February; nothing fixed further ahead"; §6 17:123–124 "nothing is exact until its cap day". But Principle 3 17:53 "Next season's cap is exact all year"; AI teams 17:164 "this year's cap (exact), next year's (exact) and the year after (their staff's projection)". So from April to February, AI teams have more information than §6 gives anyone. **Fix:** Principle 3 → "exact from cap day (late Feb); a range from December"; AI section → this year exact, next year a range until cap day.

**H8. #20 keeps a FAIL check on a rule #17 removed.** 20:249 "League-wide cash below 95 % | never | ever" (FAIL). #17 17:135–136 "No league-wide minimum… Remove `leagueCashFloorPercent`"; 17:251 "Q6 dropped". **Fix:** delete the row (or mark it superseded by #17).

#### Medium

**M1. #11 tags called public, promises now internal.** 11:21 "Tags: Future starter… — public promises", 11:46 "tags stay the public tool", Q3 11:213 "'Make it a tag' to go public" vs 11:152–154 "'Make it a promise' (was 'Make it a tag'; #40 split tags)… internal". **Fix:** update 11:21, 11:46, Q3.

**M2. "Pin" and "column" stale across #11/#12.** 11:184 "the live chart (with your pins)"; 12:196 "its current column is the live chart" (#11 is now a field with a season selector, 11:85–87); #12 §1–§6 and the What you see/build notes use "pin" throughout although 12:8 retires it. **Fix:** Locked/Set wording; "this season's field".

**M3. Adding players to the planner from other screens has no design.** 11:149–151 "Specifics later (#12 or #40's screens)". #12 doesn't define it. No owner, no rule for which spot or season is chosen by default, or what happens when the target is signed by someone else. **Fix:** name an owner and add a short spec.

**M4. #12 approved with open questions.** 12:3 "with every question yes" but 12:18 "Pin lengths and triggers are agreed in principle and need fleshing out (Q3, Q4)". Not designed: how "until a date" and "until <player> returns" end (player traded? out for the year?), what "Game type" and "Clinched" switch back to, priority between a "when out" trigger and a Locked entry. **Fix:** status should say Q3–Q4 open; add the rules.

**M5. #12 "Head coach sets chart" vs the camp suggestion.** 12:16–17 "a full refresh… the camp-opening suggestion (§6) is the same action" vs 12:168 "Accept replaces Auto entries only, or Accept and clear pins". Is a full refresh also clearing Locked entries? **Fix:** one definition.

**M6. #13 staff-hire picks: §5 not updated.** Rob 13:102–105 "3 continuous seasons… head coach or GM… two 3rd-round picks" vs §5 13:357–359 "at least 2 of his last 3 seasons… the club or clubs that meet the rule (Q4)". S13 13:71–73 says §5's readiness is unchanged, so a reader takes §5 as current. #18 18:161–162 says a champion's "coordinators and position coaches" leaving earn "staff-hire picks", but under #13 only head-coach or GM hires count. **Fix:** rewrite §5's bullet; qualify #18 §8.

**M7. #13 shows other clubs' staff as quality words; #24 Q1 switched to letters.** 13:290–291 "the middle of his word band… (other clubs see words, 09 6b)"; 13:449 "fogged view (words)". #24 24:322–323 "Everyone not on your team shows letters (#36)… ladder A becomes the letter scale". (#24's own §2–§5 still say quality words, outside this group.) **Fix:** "letter band".

**M8. #13 older sections still state replaced rules, unmarked.** S13 13:71–73 says sections 1–7 hold "read through S1–S12". Lines that conflict: 13:216–217 chain without scheme (S11); 13:220–221 approval = influence-weighted mood (S4); 13:223–224 rumours "follows the relationship rating of your GM" (S9); 13:227 "at most once a season", 13:248 "At most one release request", 13:272 "one clinic per person per year" (S7, and S13 explicitly keeps §3 unchanged); 13:369 "back-channel interest" and 13:385–387 tampering (S8); AI section 13:443–444 `fa_spender`, `ruthless` (S10). S3 13:20–29 also lacks scheme fit, which Rob took (13:94). **Fix:** strike or annotate these lines; add scheme fit to S3.

**M9. The dropped analytics policy still shows up as a coach morale reason.** #14 Rob 14:84 "Analytics policy… dropped"; #16 R14 16:113–114 says the line "is removed from #13". Still there: 13:454–455 "'Forced to follow the analytics chart' is a control reason", 14:21–22 (A2), 14:400, 14:461 "mood (policy and control)", 14:464 "demand an analytics policy". **Fix:** remove.

**M10. #14 uses the retired Aggressive / Conservative trait.** 14:86 "Aggressive / Conservative lean", 14:331, 14:392 "Innovator +0.2, Aggressive +0.1, Conservative −0.2". #95 95:38 "Aggression… Replaces Aggressive / Conservative". **Fix:** "Aggression tendency".

**M11. #14 refreshed Q5 (model report and self-scout) never answered.** 14:58–59. D4 14:168 replaces the self-scout report, but the **model report on prospects** (14:380) has no answer. A3 14:26 and §6 14:409 still use "model report weight on boards". **Fix:** ask Rob or mark it dropped.

**M12. #14 department quality still sharpens values.** A6 14:36–37 "with the department sharpening it"; A10 14:47–48 "department quality shows as the 4-block meter on its outputs"; A5 14:34. Rob 14:90–92: quality sets "only how insightful his tidbits are… Game-day odds are always exact". **Fix:** say whether the #72 analytics line is fogged by quality; drop the meter.

**M13. #15 "Culture" rename not applied.** Rob 15:99 "'Conduct and culture' is renamed Culture". Still "Conduct and culture" at 15:17, 15:26, 15:234, 15:251, 15:327–331, 15:374, 15:410, 15:456–458. (#16 uses "Culture" correctly.) **Fix:** rename throughout.

**M14. #15 meeting count with area meetings.** Rob 15:105–108 adds a meeting "when any single area falls to Very low". §6 15:378 "At most one meeting a season". Can't tell whether the cap applies per kind, overall, or per area. **Fix:** state the cap.

**M15. #15 goal steps: "points" of what.** 15:124 "Each step below costs 4 points of standing"; 15:138–139 "secondary and stretch goals 2, culture goals 1". Which area score takes the points (Goals? Winning?), and what a "met" goal is worth (code had +10 / −18, 15:187), are not stated. Can't tell from the proposals. **Fix:** a stakes table by goal tier and area.

**M16. #15 pushback swap not reflected.** Rob 15:143–149 "as a swap… This replaces §5's reasons and easing". Still in the text: §5 15:340–364, soak 15:478 "share accepted (incl. halfway)", AI 15:444–445 "win target 2+ wins above… Aggressive GMs… (03 B9)" (O7 says #44's scale), build 15:492. Also not defined: the swap odds and the "little" refusal cost. **Fix:** rewrite §5 to the swap.

**M17. #15 money limits: "designed here" vs moved.** 15:152–155 "Details designed here; #40 only carries out deals… By his spending scale, motive and wealth" vs 15:120–121 "moved to backlog #49" and O4 15:45–46 "not from a wealth rating". **Fix:** point to #49; drop "wealth".

**M18. #16 30-day tag clean slate dropped but still specified.** Rob 16:166–167 "the 30-day tag clean slate is dropped". Still in §7 16:426 and build 16:512 "the 30-day tag clean slate". **Fix:** remove.

**M19. #16 build note keeps the old warning rule.** 16:503 "Add the warning rule (last 12 months)" vs 16:269–270 "current spell at Low or Very low". **Fix:** update.

**M20. #16 your salary is underdefined.** 16:161 "the same formula as AI GMs' pay"; 16:159 "#49 sets the final area". #13's role curve (13:308) has "General manager", but you're President with a GM below you (16:254). Can't tell which curve prices the President, or what market/demand inputs an executive market uses. **Fix:** add a President row or say President = GM curve.

**M21. Reputation 1–20 → five words: no cut points.** 16:23–24, 13:292–293 store 1–20 and show five words. No proposal in this group gives the thresholds; 16:303 "−1 reputation step" is ambiguous (word step or point?). **Fix:** cut points (as #24 gives for other ladders); define "step".

**M22. #17 streak soak check can't pass as written.** 17:207 "3 of a kind in a row rare (under 2 % of runs)" with Normal at 65 % (17:80) and streak ×1.5 (17:83–84): three Normals in a row are the usual case. **Fix:** "3 Flat or 3 Big in a row".

**M23. #20 original sections keep old targets with no superseded note.** §5 20:226–232 ("Different champions 10–16", "Repeat 0–2", "Worst-to-first ≥ 2" in 20) vs R3 20:56–60 ("11–14", "1–4 back-to-backs", "0.5–1.5 a season"); §2 20:179 "20–80" vs R-Q4 20:96 "8–20". **Fix:** mark §2 and §5 rows as replaced by R2/R3.

**M24. #19 old evaluation credit still in two places.** 19:41 "exposure ×1.25 for that session (… was 'two weeks')" vs 19:87 "extra evaluation weeks" and build 19:102 "evaluation weeks per joint slot". **Fix:** "×1.25 exposure for that session".

#### Low

- **L1.** 17:4 and 18:4 "Not current until approved" while the status says approved. Remove.
- **L2.** 16:14 "Not approved yet: #15", but #15 was approved 2026-11-25 (15:3). Update.
- **L3.** 16:170 "Q8 yes, but front-office trees… pending" and 16:174 "Q8 front-office trees: yes". Two Q8 entries; drop the first.
- **L4.** #16 body cites old question numbers: 16:279 "(Q4)" and 16:472 "(Q4)" (review timing is refreshed Q5), 16:310 "(Q5)" (refreshed Q6), 16:481 "(Q7)" (refreshed Q11). Re-point.
- **L5.** #14 Rob's answers say "old Q2/Q6/Q7" (14:76, 84, 88), meaning the *refreshed* list. The old list (14:501–514) has Q7 = department size. Also 14:79 "Overrides A2", but A2 is the staff loop, not odds. Fix the labels.
- **L6.** 14:182 D5 "WAR's range narrows with quality". Overridden at 14:93; update D5.
- **L7.** #15 leftovers: 15:423 "On track · At risk · Off track" vs O1 15:24; 15:255 "Matters most…" vs O1 15:22; "fan confidence" 15:236, 15:375 vs one "Fans" value (15:18); 15:440 hot-seat "(#10)" vs O5 "(#63)".
- **L8.** 17:142 and 17:158 floor word "On track / Behind / Short" vs the one progress set in 15:546–547 "(Short = Missed)".
- **L9.** 17:71 and 17:98 "smoothing" though phase-in was dropped (no smoothing left); 17:111 "an extra game sold with the deal" vs 17:252 (starts the season after its vote).
- **L10.** 17:207 "no two consecutive seasons with the same growth": the clamp at 0 % (17:99) can produce two 0 % years. Exempt 0 % or remove.
- **L11.** 13:58 "#44, eight on the person" vs 44:7 "7 scales". 13:324 "Interest in you (Low → Very strong)": #24 added None. 13:65 "P41's coaching pull" is unexplained jargon.
- **L12.** 16:385 Hires "coordinators who became head coaches elsewhere (your tree)" vs R8 16:72–74 (your tree = executives; coaching trees are #13's).
- **L13.** 18:218 "a meddling owner can instruct you" (how? on the vote?). Not defined anywhere; define it or drop it.
- **L14.** #19 relationship words 19:64 "liked, neutral, won't work with" and 19:66 "hostile" vs #5's ladder 05:11 "Hostile · Wary · Neutral · Good · Close"; 19:62 "when tension is high" is undefined.
- **L15.** #20 3 "R-Q1 to R-Q7" vs heading 20:89 "R-Q1 to R-Q6"; listed order 5, 7, 6. 20:65 "elite (15)" is "Great" on #24's 1–20 cuts (24:116 Elite 16+). 20:212 (key rating slope ±0.1) vs 13:479 (role fit drift ±0.05): two measures for one thing.
- **L16.** 15:297 "Until power rankings exist, use `team_strength` rank with noise" reads true strength, against 15:298 "not true ratings". Mark it as a build stand-in only.
- **L17.** 15:140–142 culture goals "0–2… his vision can add one": the maximum (3?) isn't stated; 15:334 still says 0–2.
- **L18.** 17:188 "owners… may set a season-start goal around it": #15 has no cap-related goal kind.

### Backend state

| # | title | status (as stated) | side | establishes | open items |
|---|---|---|---|---|---|
| 11 | Succession planner | approved 2026-11-21 (Q1–4, 6–7 yes; changes) | management / UI | Shared projection engine; 4-season Plan view on the depth chart (scheme-shaped field, O/D/ST toggle, 5 lines a spot, UFAs disappear); flags Hole (10th-pct bar), Weak starter, Contract cliff, Decline, Thin, Decision date; private pencil marks; AI needs list replaces `need_gap` | "Add from other screens" specifics later (#12/#40); starter bar needs soak tuning |
| 12 | Saved depth charts + roster (Part B, #39) | approved 2026-11-21 (all Qs yes + Rob's changes) | management / UI (+sim hook) | Locked/Set placements; injuries keep order, numbers shift; HC-sets-chart button; saved charts with scopes and triggers incl. "Up by 21+ in Q4"; hysteresis 2; snap limit tag; PS protections, cut-down, call-ups, IR, daily waivers, counter strip | Pin lengths and triggers "need fleshing out" (Q3, Q4); sim must accept a second chart; rest of a promised starter in #7; backlog #58, #59 |
| 13 | Staff loop | approved 2026-11-24 | management | Staff morale (×0.88–1.03 in the chain); coach ties and sources (+scheme fit); approval = ties 3/2/1 blended with morale; #7 promises, shared request cards; odds not caps; contact after the regular season; market pricing curve; clinics; promotion readiness; inflow streams; staff-hire picks = 3 continuous seasons → HC/GM | Backlog #95 (done as coach tendencies), #96 (folded into #16); old sections not rewritten |
| 14 | Analytics department | approved 2026-11-25 | management / sim / UI | One director (department not modelled); public WP/EPA; game-day advice from director only, true odds, toggle; no policy; data hub (Stats + Advanced, percentile bars, D3 catalogue incl. WAR, surplus value 2026-12-01); tidbits in weekly reports; AI values by analytics scale | Challenge logic waits for the sim (A8); difficulty review with #51 (A9); model report (Q5) unanswered; backlog: owner analytics goal, "key moments only" |
| 15 | Owner model | approved 2026-11-25 | management | Five areas (Culture renamed), Winning ~0.55, weighted mean, no worst-area rule or 85 cap; meeting at overall Low or any area Very low; grace = discounted misses by patience, fireable any year; visible expectation with scaled step outcomes; culture goals 0–2; pushback as a swap; owner words on #24 ladders | Money limits (O4) moved to #49; body sections not rewritten |
| 16 | Your career after a firing | approved 2026-11-25 | management / UI | Fired continues the save; unemployed phase; job market (interviews, offers, guarantee); one reputation ladder; résumé (+Deals, Hires, Awards, tree); owners remember; Exec of the Year; front-office trees (3-season mentor); assistants' ambitions with keep-him rule; your salary from the club budget (−10 % max); inherited promises at half cost | Salary's budget area waits on #49; #68 decides background seeding; still says #15 not approved |
| 17 | Cap changes | approved 2026-11-27 | management / data | Cap = revenue growth (year types Flat/Normal/Big with streak odds, TV deals 5–11 seasons with four jump sizes, local term ±1.5); never falls; no phase-in; December range + late-Feb cap day; staff narrow the range; 90 % cash floor only, five guardrails; AI planning by outlook; Revenue/Fixed setting | None listed (all Qs answered) |
| 18 | Changes between seasons | approved 2026-11-27 | management / sim rules | Competition committee: proposals from triggers, top 3 on ballot, Yes/No, 3/4 supermajority, effective the season after; override → Commissioner mode; catalogue only of sim-read rules; schedule changes (extra game ≤ 20, international games, playoff field); scheme and carousel trends | Bye spread waits on 01 Q3b; stadiums with #104; expansion and relocation later; catalogue grows as the sim reads rules (2026-11-30) |
| 19 | Joint practices in camp | approved 2026-11-19 | management | #22 joint session (growth/injury ×1.1); up to 2 partners × 2 days, host ≤ 1; ×1.25 evaluation exposure, +4/+6 % scouted; scuffle formula, brawls; you own booking, delegable to HC; AI books by same rules | Cross-team relationships from joint practices handed to #5 (Q7) |
| 20 | Enhanced soak test | approved 2026-11-29 (R-Q1–R-Q7 yes) | process / research | Soak register as the to-do list (313 checks: 155 built, 34 partly, 66 missing, 58 waiting); every target sourced and dated; target review stale vs real; champion variety, draft outcomes, rating-effect test, staff-effect test added; 3 seeds × 20 seasons | 66 missing + 34 partly checks for the next soak pass; watch items to diagnose; injury research note (original Q4); group8 rows wait for merge |

---
# Block 3

# Review group 3: proposals #20 (register) to #30

### Findings

#### High

**H1. #36 replaced the number bands for other teams' players and staff with letters, but #25, #24, #26 and #30 still describe the old display**
- 36-scouting-reveals.md:65-69: "Letters for everyone not on your team ... This replaces #25's 'others ±2 number bands' ... and #24's quality words for other clubs' staff."
- 25-exact-ratings.md:71 "Best band ±2 (03 #8's '80–84'); meter tops out at 3 blocks"; :138 "Floor ±2 for any rating"; :185-186 "Rival starter ... ±3 (3)", "Free agent ... ±7 (1)"; :256-257 width rows for "Another team's player"; Q2 :337. None of these has a superseded note.
- 24-wording-standard.md:99 "everyone else's staff | Quality word + meter"; :194 "Quality word (ladder A) + meter"; :231 "Staff ratings ... Others: Word".
- 30-why-scope.md:113 "Other clubs' staff (words) | Word, meter, span ('Average to Good')"; :149 "Another club's DC ... **Great** ... between Good and Elite".
- 26-proficiency-position-or-role.md:203 "others' players show the band your scouts believe".
- Fix: add a superseded-by-#36 note to #25 §1/§3/§4 (others' rows) and Q2. Change #24 §1/§3/§5 and #30's table and example to letters. Say whether proficiency for other teams' players shows as a letter.

**H2. #24's design text ignores Rob's answers to Q1 (letters) and Q4 (names)**
- 24-wording-standard.md:322-323 Q1: "letters, not quality words ... the quality ladder A becomes the letter scale everywhere it was used (scout grades, the summary beside your own staff's numbers, game-grade bands)". The body still defines ladder A as Poor…Elite with cuts (:112-120), "8.2: Average" (:119, :215, :266), principle 6 "'Elite' is the top quality step" (:88), Handbook "Great: among the better coaches" (:269-270), and the soak target "Poor 25 % · Average 35 % …" (:295-296).
- Q4 (:325): "'Atmosphere' stays for the locker room; the stadium becomes 'Home-field advantage'". The H table says the opposite: "Locker-room mood ... renamed from 'atmosphere' (Q4)" and "Home crowd ... renamed from 'home atmosphere' (Q4)" (:166-167). The same goes for §5 :242 and :246, and for 30-why-scope.md:108 "home crowd". (41-approval-groups.md:52 already uses "home-field advantage".)
- Not fleshed out: no cut points map the 1–20 and 0–100 scales to the 13-step letter scale (:184).
- Fix: rewrite ladder A as letter cuts per source scale, apply the Q4 names, and re-base the soak target on letters.

**H3. The band-narrowing numbers in #25 and #28 disagree, though #28 claims to own the one formula**
- 28-practice-report-duty.md:42 "0.3 × accuracy ... **One formula for own-player bands, owned here** (#25 uses it)"; :54 "0.3 is the placeholder".
- 25-exact-ratings.md:99 "`shrink` ≈ 0.2 a week (placeholder; 0.3 in today's code, lowered ...)"; :167 the scenarios are computed with 0.2.
- The worked shapes conflict as a result:
  - 8-year vet: #28:51 "exact by about week 1–2 (week 6 weak ...)" against #25:109-110 "exact by about week 4 ... around season end with poor ones".
  - Rookie: #28:50 "ends his first season about ±3 with an average reader" against #25:181 rookie starter "±5 (2)" at season end.
  - FA veteran: #28:52 "a veteran signed in March is exact by about week 9" against #25:177 "6-year vet, signed in free agency ... ±1 (3)" at season end, never exact.
- Fix: pick one shrink value and recompute the shapes in one file; the other file cites it.

**H4. The register misses most proposals approved since 2026-11-29, though #20 says each new approval adds its rows**
- 20-enhanced-soak.md:27-28 "Each proposal approved from now on adds its rows".
- 20-soak-register.md:3-4 claims "every approved proposal's soak section", yet it has no section for these approved proposals, all of which have a soak heading: #56, #65, #69, #70, #85, #86, #90, #91, #92, #93, #97, #98, #99, #101, #104, #107, #109, #111–#117, #119, #121, #123–#128, #132–#134, #136, #137, #140, and 04-tendencies-review (approved 2026-12-03).
- Fix: add their rows, or state the cut-off date in the register header.

**H5. #22's status is stale, and other proposals rely on it as approved**
- 22-practice-types.md:3-6: "revised 2026-11-19 ... For Rob's final look before approval"; :281 "Left for the final look: none beyond confirming this write-up."
- 127-training-camp-focuses.md:6: "Practice (#22, approved and built)".
- 26-proficiency-position-or-role.md:3 and :160 approve practice reps by "#22's rep plan".
- 20-soak-register.md:100 lists #22 under "Skipped (not approved)", so #22's soak checks (:258-260) are in no register.
- Fix: record Rob's approval and date in #22 (or flag #26 and #127), then add #22's soak rows to the register.

#### Medium

**M1. #24 Q3 and Q6 are answered but not reflected in the text**
- Q3 "one 'Fans' value" (:324), yet §2C (:130-132) and §5 (:245) keep "fan confidence" as a separate value. 30-why-scope.md:108 does the same ("Approval, fan confidence, home crowd").
- Q6 "only their potential is banded" (:328): §3 (:192-207) has no potential row for your own staff.

**M2. #24's Q7 status is stale**
- 24-wording-standard.md:3 "Q7 waits on backlog #40"; :329 "waits on a full review ... (backlog, see below)", but nothing appears below.
- 40-trades-contracts-fa.md:182 already decided: "'Ruthless' replaces 'Cutthroat' as the GM label (#24 Q7)".
- Fix: mark Q7 answered by #40.

**M3. #24 Q11–Q21 have no recorded answers**
- The answers block (:321-330) covers Q1–Q10 only, but :348-374 list Q11–Q21 as "Recommend" items, and the text was already changed to match them.
- Fix: record Rob's answers, or note that they were approved with the status-line "consistency fixes".

**M4. #23: principle 2 contradicts Rob's answer on names**
- 23-league-identity.md:45 "Every typed name is checked" against §4 :105 "**No blockers on names you type** (Rob 2026-11-27)".
- Fix: principle 2 should say shipped and AI names are checked.

**M5. #23: AI rebrands are "In", but the AI section says "later"**
- :98-99 "AI rebrands ... **In** (Rob 2026-11-27)" against :157 "Rebrand rarely, later, from the hand-made pool". Q7 (:201) recommended "after v1".
- Neither says whether AI rebrands are in v1, or who writes the per-city name pool (01 B4's alternates are deferred, :20-21).

**M6. #23's rebrand is not fleshed out**
- No numbers for the fan dip (:92 "scaled by how old and established") or the merchandise bump (:93).
- "Generate fresh at launch ... players, staff and the rest" (:75-76): "the rest" is undefined (owner? cap books? fan mix?).
- The $8M is "paid by the owner" (:91), but nothing says how that affects owner standing, or what happens when the business layer is Off.
- :149-150 calls the rebrand "an owner decision", against Rob's "your decision, no owner talk" (:212).

**M7. #23: the stadium-name rule versus the #104 interaction**
- :89 "Not the stadium name ... only at team creation or with a relocation" against :163-164 "a new stadium may come with a rebrand".
- Fix: say whether a new stadium in the same city keeps its name.

**M8. #22: "going past the defaults" sits badly with the hard limits**
- :208 "20 %+ more field time, two padded blocks" gives a mood reason, but :181-182 cap field time at 3 h and camp at "1 padded block a day", and :26 says "the planner never lets you break them".
- Fix: say what "defaults" means (the preset?) and whether two padded blocks in a day are ever legal.

**M9. #22: intensity and the field toggles have no numbers**
- :60 "Intensity (Light / Normal / High) ... scales training, fatigue and injury alike" gives no multipliers.
- "Weather and crowd noise are toggles": their effect is undefined.
- Acclimation days: "count from the pro rules at build" (:182); #127:6 already uses 5.

**M10. #27: §4 contradicts the trait table on clutch, and Q6 is still open**
- :138 Clutch "Grows a little with big-game experience" against :183-184 "Hidden traits: fixed for life, except injury proneness ... and healing".
- Q6 (:239) "_TBD (Rob)_" with no owner or date. Status :4 "Q6 TBD".

**M11. #27 direction 1 (coaches' group sliders become position proficiency) was never carried out**
- 27-traits-alignment.md:77-80 "coaches' group sliders become **position proficiency** ... _Design in #13_".
- 13-staff-loop.md:121 (approved 2026-11-24) still has "33 ratings 1–20 (24 shared + 9 group sliders)", and #27 itself keeps "the 33 ratings" (:170). #24 :98 ("group grid") and #30 :111 ("slider → stretch") also use sliders.
- Fix: mark direction 1 as dropped or pending, with an owner.

**M12. #28 points to practice-grade meter cut-offs that #25 does not define**
- 28-practice-report-duty.md:44 "with the 4-block meter (cut-offs in #25 §4)". #25 §4 (:145-151) has columns only for ratings, potential and letters.
- Fix: add a practice-grade column (by error sd), or define the cut-offs in #28.

**M13. #30: the effective-rating arithmetic disagrees with itself, and #30 is the place where the arithmetic is shown to the player**
- :111 "Play-calling 16 × stretch 92 % (load 12 / 10)" gives 14.7.
- :146-147 "effectiveness 83 % → 16 × (0.6 + 0.4 × 0.83)" gives 14.9, not the "14.7" shown.
- Fix: use one formula, the one #13 or 04 A4 owns.

**M14. #30's status never says "approved"**
- :3-5 "reviewed by Rob ... and revised ... Folded into 00 ... on Rob's go". The register (:348) and #24 treat it as approved.
- Fix: state "approved" with the date.

**M15. Register: some rows are marked ok against targets looser than the proposal sets, with no proposal change**
- #41: 41-approval-groups.md soak "Each group spreads across all five words" against register :403 "ok 3.6 / 3.2 / 3.0 of 5 (target 3–5)".
- #06: 06-locker-room-escalation.md soak "should be near zero" against register :151 "ok 10.1 (row allows 0–15)".
- #10: register :205 "row target relaxed to 0–10 · ok 6.8" against #10's "0".
- #20 R2 (20-enhanced-soak.md:33-34) says the proposal that changes a target updates it.
- Fix: mark these rows "watch (target loosened)" or update the proposals.

**M16. Register: the "Rostered 90+" target is stale**
- #20 R-Q4 (20-enhanced-soak.md:38, :96) resets it to "about 8–20".
- The register still shows "Rostered players rated 90+ | 14.8 | 20–80" (:65) and calls #26's 8.4 a **watch** (:339), which is in band under the new target.

**M17. Register: the skipped list contradicts the file itself**
- :100 "Skipped (not approved): #04, #20 ..." but 20-enhanced-soak.md:3 is "approved 2026-11-29", and the register carries a "#20 Staff-effect test" section (:642).
- #04 is now superseded by the approved 04-tendencies-review, which has no rows; the #74 rows (:547-557) may be stale against it and #137 (can't tell from the register).

**M18. #26 relies on a Scheme guru decision that has no home**
- :171 "Scheme guru is **not** applied here (see #3, question 6 there)". #3 Q6 is "TBD in backlog #35" (03 status), and #35 is parked (35-traits-review status).
- Fix: state the rule in #26 or name an owner.

#### Low

**L1. #25: leftover note and section order**
- :278-279 the note "#24 ... says 'exactness removes the meter'" is outdated; #24 :289-291 already says four blocks.
- The "### 3b" heading (:120) comes before "### 3." (:134).

**L2. #25: rounded figures don't match the formulas**
- The factor table's "×0.6 (poor) to ×2.0" (:161) doesn't match #28's formula: 0.64×0.9 ≈ 0.58 to 1.4×1.1×1.5 ≈ 2.3.
- The error floor "about ±4 for a skill-20 judge ... ±7–8 for skill 1" (:126-127) gives 3.3 and 8.4 by the formula.

**L3. #25 and #36: "stop scouting" scenario ignores public floors**
- #25 :257 "% scouted falls 25 a year" to 50 % ignores the public floor of "~80 / ~90 %" for year-4+ starters and stars (:230), which "nothing ... takes a player below".

**L4. #25 says #24 adopts the bands display option, but #24 never mentions it**
- #25 :283 "(#24 adopts it)": #24 has no "Ratings: number and meter / bands" option.

**L5. #26 gives two position counts**
- :59 "~26 positions per player" against :124 "25 positions".

**L6. #26's soak check is ambiguous**
- :233 "90+ players per position" doesn't say whether this means overall or proficiency; the register maps it to overall (:339).

**L7. #27: "one master list" against "own lists"**
- :86 one preferences list against :166 "preferences (own lists)" and :153 "Player list | Coach list".

**L8. #27: the coach label list has no owner**
- :233 "(to be edited later)", with no owner.

**L9. #28: an undefined cost and an unbacked cross-reference**
- The on-request full evaluation's "small one-off load" (:60) has no number.
- #22 :90 says a scrimmage is "evaluated like a game (#28)", but #28 says nothing about scrimmages.

**L10. #22 uses "Fine" where #32 uses "Normal"**
- 22-practice-types.md:146 "Rested ×1.0 · Fine ×0.9" against 32-rust-fatigue-wear.md:94 "Rested 1.0 · Normal 0.9". #24 :169 uses "Fine".

**L11. #22's intensity words are missing from #24**
- #24 lists them as existing (:49) but leaves them out of its H states table (:163-178).

**L12. #23: stale words left in the file**
- :4 "Not current until approved" sits inside an approved status.
- Q2, Q5 and Q7 (:190-201) still read as recommendations; "Rob's answers" overrides them without inline marks.

**L13. #29 (replaced by #49 B7) is still cited as current, and is self-contradictory**
- #24 :285-286 "#29 sponsors ... #29's three words" and Q21 "#29 owner stance" (:373) still cite #29; they should point to #49 B7.
- Inside #29, the old sections keep "Rainmaker" (:228, :312) and "Conduct and culture" (:243), against P5 and P2. Acceptable as a record, but the file still says "Group 9 ... Not current until approved" (:5-6).

**L14. #30's owner-area examples don't match #15's areas**
- :107 "results, goals, budget, behaviour, conversations", against #15's areas as cited in #29 P2: Winning, Money, Culture.

**L15. #21: undefined term, duplicate row and open research**
- :74 "fringe player" is undefined.
- Register :126-127 lists the scout leaning check twice.
- The Q2 research ("to be set from Q2's research", :154; :231-233) has no owner or note.

**L16. Register: the counts and an approved section don't add up**
- The tables hold 73 "missing" rows outside the calibration card, against the 66 stated (:41-42). The gap is the 7 staff-effect rows (:647-653), which the counts leave out without saying so.
- #20 R3's champion targets ("11–14 different champions in 20 seasons", 20-enhanced-soak.md:54-60) have no register rows.

**L17. Register: one row quotes #09 wrongly**
- :180 "accepted by most (near half)" against #09's "accepted by most GMs".

**L18. Register: rows carry no source or date**
- #20 R2 (:33) asks for "source and date" on every check; no register row has them.

**L19. Two files are numbered #20**
- 20-enhanced-soak.md and 20-soak-register.md.

Register checks against the cited proposals that matched: #02/#21 (all numbers), #03, #05, #07, #08, #09 (except L17), #11, #12, #13, #15, #16, #17, #18, #19, #25, #26, #28, #30, #31, #36, #38, #44, #45, #62, #87, #88, #94, and the #20 staff-effect rows.

### Backend state

| # | Title | Status (as stated) | Side | Establishes | Open items |
|---|---|---|---|---|---|
| 20R | Soak register | Living audit, written 2026-11-29; test tiers 2026-12-02; calibration card 2026-12-03 | process | Every approved check marked built / partly / missing / no system; test tiers 1–3; 313 checks + 26 calibration | 66 missing, 34 partly; ~40 newer approved proposals not added (H4); stale 90+ target |
| 21 | Draft soak | Approved 2026-11-19 | process (mgmt) | Draft-class soak: league-relative Star / Starter tiers, bust and hit rules, three-cause split with "other" FAIL >20 %, scouting proofs, 3 seeds × 20 seasons | Q2 research on hit and bust targets; Star targets unset; nearly all rows missing |
| 22 | Practice types | Revised 2026-11-19, awaiting final look (others call it approved and built) | management | Three blocks a day; level then focus (half standard, half focus); rep plans and practice groups; fatigue scaling; block 3 extra work 20–95 %; limits bar | Formal approval; intensity, weather and noise numbers; acclimation count |
| 23 | League identity | Approved 2026-11-27 | management / UI | Slot = franchise, identity = costume; build your own team (free-text city, Continue / Relaunch, fresh roster option); rebrand rules ($8M, draft-day unveil, throwback); shipped history shown at setup | Fan dip and merchandise numbers; AI rebrand timing and name pool; "the rest" of the fresh option; no system built |
| 24 | Wording standard | Approved 2026-11-20 (Q7 waiting) | UI / data | Number vs word rules; ladders A–I; own staff exact; reference table; ladders.json and label_for | Q7 (decided in #40, not recorded); Q11–Q21 unrecorded; body not updated for Q1 letters, Q3 Fans, Q4 names, Q6 |
| 25 | Exact ratings | Approved 2026-11-20 | management | Seasonal reopen; opening widths and floors by year; exact only for own year-4+ players; meter cut-offs; potential yearly step, S-curve scouting margin, public floors | Others' rows superseded by #36 letters (no note); shrink value conflicts with #28; % specifics in #36 |
| 26 | Proficiency per position | Approved 2026-11-19 | management / sim | 25 positions with roles nested; position floors incl. cross-group; linear scaling; weekly growth (games +1, practice +0.3 × rep value, cap 90 without games) | Sim per-role snaps (queued note); Scheme guru rule; 4 soak checks missing |
| 27 | Traits alignment (one person model) | Approved 2026-11-19 | management / data | One person layer for everyone; four kinds of item; all traits 1–20; coaches get the mind traits; shared systems rule; coach label list | Q6 (what changes for life) TBD; sliders → proficiency not done (#13 keeps sliders); owner and GM mapping left to other proposals |
| 28 | Practice-report duty | Approved 2026-11-19 | management | Duty per side (load 2, coordinator by default, uncovered 75 %); accuracy formulas; weekly note and full evaluation design | Shrink and shapes conflict with #25; practice-grade meter cut-offs; on-request load size |
| 29 | Sponsors | Replaced by #49 B7 (2026-11-26); kept as a record | management | Historical slots, offers, obligations and fan-reaction model; superseded by one choice a season | None (record); cross-references in #24 should move to #49 B7 |
| 30 | Why? scope | "Reviewed by Rob 2026-11-19 and revised" (no explicit approval) | UI | May / may-not list; two-level signs; two arithmetic exceptions (own staff effective, cap rules); per-kind table; payload shape; click, not hover | Explicit approval; unit test over every kind (partly); examples stale vs #36 and #24 |

---
# Block 4

# Review group 4: #31–#45

### Findings

#### High

**H1. #37's design text and build notes contradict its own status and #108.**
- 37:3 "Q1 no (DL and Edge both keep Power rusher) ... **Done with #108**"; 37:28–37 still renames "LB → **Signal caller**", "S → **Takeaway artist**", "DL → **Bull rusher**", "**Precision kicker**", "add **Directional punter**".
- 37:55 Build notes: "Rename the five labels ... drop the long-snapper archetype; add Directional punter".
- 37:44, 51, 64 "**same 12 labels**", "About 10 % are Steady; Locker-room cancer stays rare". But 37:68–73 renames these to Balanced and Me first and makes "18 types plus Balanced".
- 37:99 "S **Playmaker stays**" and 37:11/83–86 (Power back, Receiving back, the Every down "close together" rule) are overridden by 108:171 "Robber and Playmaker go", 108:173 "Power back becomes **Between the tackles** ... **Pass-catching back**", 108:29 "Field general → Green dot", and 108:111 "replacing #37's 'close together' rule".
- Problem: anyone building from #37's body or build notes gets the wrong names.
- Fix: put a "superseded by Rob's answers and #108" note on §1–5, Build notes and Soak checks, or rewrite them to the final list.

**H2. #31 waits on lapse multipliers from #32, and #32 never defines them.**
- 31:10 "energy and rust multipliers wait on #32"; 31:40 "more with low energy (#32) or high rust".
- 32:73–74 only says "Concentration lapses stay with the hidden rating too". It gives no factor for energy or rust.
- Problem: a sim item that has been built has no number for this.
- Fix: add a lapse multiplier to #32 §1 and §4 (for example × (1 + (80 − E) ÷ 40) below 80 and × (1 + R)), or say in #31 that lapses ignore energy and rust.

**H3. #32's game-day example contradicts #31's one-sided game form.**
- 32:197 "→ a good day +1 → 73".
- 31:30 says "inconsistency only takes away", and 31:45 says "plays to his ratings or has an off day".
- Fix: change the example to "a normal day ±0" or "an off day −1".

#### Medium

**M1. #24 and #32 use different fatigue words.**
- 24:169 "Rested · **Fine** · Tired · Exhausted"; 32:92 "Rested < 0.15 · **Normal** 0.15–0.35". 32:94 and 32:166 also use "Normal".
- Fix: pick one word. "Normal" collides with class strength's "Normal" (24:175), so "Fine" may be the better choice.

**M2. #32 and #33 are still unapproved, but approved proposals cite them as settled.**
- 32:6 "For Rob's final look before approval"; 33:5 "Not current until approved"; 33:328 "**Open:** Q1 tier lines and Q2 the injury list".
- #31 (approved and built), #24 H and #36's medical track all rely on them.
- #33 also mixes statuses: 33:330 Q14 "_Approved in chat._" and 33:332 "nagging injuries (Rob 2026-11-22, approved)".
- Fix: get the two approvals, or state the status of each part in the header.

**M3. #33 still uses its own low-certainty rule, which #36 replaced.**
- 33:245–246 "simply gets the **lowest certainty**: the widest, slowest-narrowing bands".
- 36:156 "Injured or missed season | ×0.7 (replaces the separate low-certainty multiplier, #33)".
- Fix: point #33 §9 to #36's access factor and keep only what #36 does not cover. Also say whether #2's projection difficulty still applies on top.

**M4. #36: a visit gives either +30 medical or 100 % medical.**
- 36:139 "A visit ... **+30** (your doctors)"; 36:144 "Your physical ... or a visit's exam | **to 100 %**".
- 36:219 example "50 + 30 = **80**", and 36:201 "~30 visit players at 80 %+".
- Fix: decide whether a visit's exam is the physical. If it is not, drop "or a visit's exam" at 36:144.

**M5. #33 uses three different days for the playing-hurt decision.**
- 33:213 "The call is yours at the **Saturday stop**"; 33:273 "your **Friday** call"; 33:330 "your call on **Friday**".
- The rest of the folder uses the Saturday stop (22:245, 28:59).
- Fix: change both Friday mentions to Saturday.

**M6. #35 Rob's direction breaks his own rule and #31's ceiling principle.**
- 35:72–73 "Nothing that pushes past a rating's or tendency's limit".
- 35:74–76 then lists "**Primetime** (plays up in night and national-TV games)", "**Rally** (plays up only when his team trails late)" and "**Spark plug** (... raises ... stamina and hustle by about 10)".
- 31:30–31 says "**One exception: clutch**". Clutch already covers "late and close" (31:41; 27:138).
- Problem: Rally and Primetime overlap clutch, and all three play above his ratings.
- Fix: when #35 returns, define these as clutch-style shifts (two-sided, averaging zero) or as moves inside a range, and say how they stack with clutch.

**M7. #35 keeps the cut items in its table and leaves "group gurus" undefined.**
- 35:30–33: the design table still has Hometown kid, Football family, System product and Fan favourite. 35:77 says "Rob's earlier dislikes: Hometown kid, Football family, System product, Fan favourite".
- 35:41 cuts QB whisperer as "the QB position-group slider", but 35:78 keeps "the group gurus" with no definition.
- 35:75 "Weather player (name to be changed".
- Fix: strike the disliked rows, define a group guru and how it differs from the slider, and give Weather player an owner for its name (#70).

**M8. #40 says tampering and multi-team trades come "later", but both have since been decided.**
- 40:140 "**Tampering: later** (its own small item"; 40:77 "Backlog #60 tampering ... added". But 60:3 says "dropped by Rob 2026-11-22: tampering is out of the game".
- 40:151 "**Multi-team trades: later**" and Q6 (40:274). But 61:3 says "approved by Rob 2026-11-22".
- 42:18 and 42-what-exists-notes:99 also list "#60 tampering".
- Fix: add superseded notes ("tampering dropped, #60"; "multi-team trades: #61").

**M9. #40 A2 does not include the later renegotiation rules.**
- 40:109 "**Windows:** your own players any time"; 40:110 the 26-week block "becomes the player's choice".
- 40:61–67 adds "a raise only 12 months after the last one" and "allowed in season up to the last regular-season game", and says "the real rule replaces the 26-week block".
- Fix: update A2 so it states the 12-month raise rule and the in-season deadline, and says whether "I just signed" stays as a player refusal.

**M10. #40's "A" labels point to different things.**
- In Rob's review, 40:45 "**A8, signing reasons**". In Part A, 40:158 "### A8. The undrafted scramble".
- 42:99 "(A8's signing reasons)" and 45:98 "(A8 signing reasons, #40)" follow the review list, which has no section.
- Fix: give signing reasons a real section (say A5b) and update both references.

**M11. #42's agent relationship ladder conflicts with #24.**
- 42:70 "Hostile, Wary, Neutral, Good, Close" (also 70:28; 05:11).
- 24:101 and 24:130 put "agent relationship" on ladder C (Very low → Very high, with an arrow).
- Fix: change #24 to use #5's relationship ladder for agent ties (and add it to the H table), or the reverse.

**M12. #42 still has planted rumours and rumour testing, which #63 dropped.**
- 42:51 "Media | ... leaks, **planted rumours**"; 42:172–173 "#63 ... how you test them, and who can plant them"; 42:124 "E4 planting".
- 63:3 says "Q4 no (no testing ...); Q5 no (no planting by anyone: only real leaks)".
- Fix: change the Media row to "leaks, public trade demands" and add a note that #63 settled testing and planting.

**M13. #41's Media design does not include the later refinement from #55.**
- 41:34 "media approval (built), moved by events not a formula"; Build notes 41:76 say "media becomes a reasons list".
- 41:106–108 "**Refined by #55**: Media approval reads the **reporters' ties with you, weighted by reach**".
- Fix: update Part A's Media row and the Build notes.

**M14. #38 cites #44 for things #44 does not contain.**
- 38:17 "their GM's method (#44: position sliders, need, scarcity, character and small-school costs)"; 38:106 "by #44's pick values"; 38:98 "#44's horizon".
- #44 A3 (44:63–67) routes the draft through "#9's value ... on the roster after the pick" and removes the need bonus (44:163). It has no scarcity term and no pick values; pick values and the horizon belong to #9. AI draft logic is now #109.
- Fix: change the references to #9 and #109.

**M15. #38's production blind spot needs college stats, and no proposal owns them.**
- 38:78–79 "**Prospects have no college stats today.** This needs season stat lines made from his ratings ...".
- Fix: name an owner (#2 class generation or a new backlog item).

**M16. #34 does not say how slot values become position values.**
- 34:94–98: one value per slot (LT, LG, left end, Mike, nickel, returner ...) feeds "market.json's position shares" and `draftValueShift`, which are per position.
- No rule for combining slots into a position (for example max, mean, or weighted by snaps), and none for the returner and LS.
- Fix: add the combining rule to §5.

**M17. #45 role terms have no on-field definition and overlap #40's promises.**
- 45:136 "**Star** · **Starter** · **Rotation** · **Backup** · **Bottom of roster**"; 45:140 "tracked by starts and snap share".
- No thresholds are given, and Star versus Starter can't be told apart by starts.
- #40:53–54 makes "Franchise player, Cornerstone, Day 1 starter ..." into promises. 45:137 "Names placeholder until #70", but #70 has no role-term list.
- Fix: give snap and start thresholds per term, say whether a role term and a starter promise can sit on the same deal, and add the names to #70.

#### Low

- **L1.** 34:33 and 34:167 still say "RB and C near the bottom" / "RB and C low", but 34:74 (Rob 2026-11-21) now reads "RB: small in the middle, big at the top". The status (34:3) does not mention the 11-21 changes. Fix: update principle 3 and the status.
- **L2.** 34:44 "Placeholder: 2,000 games per cell" vs 34:103 "3,000 paired games a cell". 34:150 "in full and fast mode" vs 34:154 "fast mode is not used for values". Fix: align the numbers and say fast mode is a comparison only.
- **L3.** 33:302 Q2 "~18 injury types" vs about 37 rows in the §2 table. 33:329 Q14 comes after the "Open:" line, so the questions are out of order. Fix: tidy the questions list.
- **L4.** Units differ: 33:209 aggravation is "adding 1–3 games" but 33:337 nagging is "adding one week". Fix: use one unit.
- **L5.** 33:183 "× the healing factor" for the cliff-age chance does not say which factor: §3 (1.3−0.6h/20) or §6 (1.5−h/20). Fix: name it.
- **L6.** 33:141 medical centre "× 0.95–1.05" vs 32:91/110 "0.95–1.1". Neither maps facility level 1–5 to the range. Fix: give a per-level table.
- **L7.** 32:87 "taskmaster ×1.12, player's coach ×0.92": #95 (95:43) replaced these traits with the Coaching style scale. Fix: interpolate along the scale.
- **L8.** 40:25 "Rob's engine review (2026-11-21, **in progress**)" under an approved status. Fix: drop "in progress".
- **L9.** 40:280 Q10 approval limits include "Franchise or Cornerstone players", but A11 (40:187–188) lists only guarantees and first-round picks, and 40:53 makes those two names promises. Fix: align.
- **L10.** 41:62 "(#24 Q8 already flagged ...)": the owner-goals item is #24 Q5 (24:326). Q8 is media pressure. 41:38 example "Buy-in: **Good**" uses a quality word, not ladder C. Fix: change to Q5 and "High".
- **L11.** 42:121 "Your own staff show numbers, others words (00 §15's rule)": #36 (36:65–69) now shows letters for everyone not on your team. Fix: say letters, or say agents are an exception.
- **L12.** 35:40 gives agents a "Networker" trait, but 42:40 says "Network and client care were dropped (Rob)". 35:39 cites "#67 trees" for coach developers, but #67 is front-office trees (16:63; 44:189). Fix: reconcile when #35 returns.
- **L13.** 44:132 "a Gambler burned twice can become **Cautious**": Cautious is a scale end, not a label (44:95–105). 44 does not settle the gap at 44-what-exists-notes:161 ("Ruthless" label = scale word on the same card), and #70 lists it as settled. Fix: say "loses the label" and add a one-line ruling on Ruthless.
- **L14.** 45:259 suggests backlog "#73 Player finances", but 45:4 says #73 merged into #45 (73:3 "dropped and merged"). Fix: strike it.
- **L15.** 45:55 uses "Winning: matters a lot ++", and #24 Q18 (24:364–366) moved importance to ladder D ("Strong"). The ++/+/−/−− marks are #30's Why? signs (24:326). 45:44 tax "None · ... · Very high" reuses ladder words from C and D. Fix: use ladder D words, and confirm that the fit marks may share #30's symbols.
- **L16.** The notes files contain stale statuses and have no "snapshot" banner:
  - 40-what-exists-notes:158, 310 "#06 (not approved)", "#05 / #06 (not approved)"; :24 "#17 ... **not approved**". These are now approved: 05:3, 06:3 and 17:3.
  - 40-what-exists-notes:59 "Q7 Cutthroat waits on #40".
  - 42-what-exists-notes:72, 102–106: #05, #06 and #07 marked "not approved".
  - 44-what-exists-notes:80–81 "Decided in #24 Q7": #24 Q7 actually reads "waits on a full review" (24:329).
  - Fix: add "fact snapshot 2026-11-21; statuses since changed" to each header.

### Backend state

| # | title | status | side | establishes | open items |
|---|---|---|---|---|---|
| 31 | Consistency | approved 2026-11-19; sim side built (95d0174); game-form odds raised 2026-11-22 | sim / management | No luck setting. One-sided off days from consistency, lapses from concentration, two-sided clutch (±5). Practice off weeks, re-centred. Game-day rating order. | Clutch two-sided is "queued for the sim". Energy and rust lapse multipliers wait on #32 (not defined there, H2). Sim re-checks league numbers with the higher off-day odds. |
| 32 | Rust, fatigue and wear | revised 2026-11-19, awaiting Rob's final look (not approved) | sim / management | Energy E per play with recovery and workload. Fatigue F (daily), wear W (season) and rust R, each with words and effects. Travel loads, out-of-shape camp, staff and facility roles. Career load as a hook. | Final approval. Energy recovery rates to tune in the sim. Effect sizes to tune. Career load later (with #20). |
| 33 | Injury impact on ratings and potential | revised 2026-11-19, not approved; Q14 (playing hurt) and nagging (2026-11-22) approved | management / sim | Five tiers by games out. About 37 injury types with primary and secondary ratings. Recoverable owed loss with pre-injury marks at about 2× regain. Potential-loss rolls. Concussion window. Proneness and healing drift. Playing hurt. Injured prospects. Nagging injuries. | Q1 tier lines and Q2 injury list for Rob. Loop soak for aggravation and nagging. |
| 34 | How much each position matters | approved 2026-11-20 (RB watch row 2026-11-21) | sim / data | Paired-seed slot test at 60/90/99. Full engine only. Value table (QB = 1) feeds #9 `pos`, market shares and draft shifts once the §4 watch items pass. Fix pass QB → separation → back → line. | Fix pass running. Management keeps today's values until the watch items pass. Slot-to-position mapping undefined (M16). |
| 35 | Traits review | in progress, parked 2026-11-28 | management | Traits few and rare. Rob's partial direction: Primetime, Weather player, Rally, Spark plug; coaching traits stay. | Whole proposal to finish. Q1–Q4 unanswered as written. Weather player name. Group gurus undefined. Conflict with the clutch and ceiling rule (M6). |
| 36 | What scouting reveals | approved 2026-11-20 | management / UI | Three tracks (football, character, medical) with their own %. Organisation sets speed and judging sets accuracy. Unlock ladders. 100 % payoff. Letters for everyone not on your team. Source gains, access factors, scouting jobs and queues, coverage targets. | All gains are placeholders to tune. Visit medical gain vs physical (M4). |
| 37 | Confirm archetypes | parked 2026-11-28; "Done with #108" (2026-11-30) | management / data | Final play styles (via #108). Personality types derived from traits: 18 plus Balanced, with renames. Staff get the same types. | Card placement of the personality type "to be decided". Body and build notes are stale (H1). |
| 38 | Draft board, draft day, risers and fallers | approved 2026-11-28 | management / UI | Consensus as rolled gap bands (August → draft day) with talent multipliers, monthly wobble and shocks. Public top 200 only. Blind spots (production, measurables, school). Director tiers. Draft room with reach and steal tags. | College stat lines have no owner (M15). Mock-draft logic is in #109. |
| 40 | Trades, contracts, FA and signings | approved 2026-11-21; additions 2026-12-01 (renegotiation, pay cuts) | management / UI | Cap planner (4 seasons, pressure-weighted prices). Extension, rework and restructure. Trade tags as messages, the rest as promises. Tags and tenders, option, FA days, verbals, visits. Trade finder, block and offers. Comp-pick projection. UDFA budget scramble. Holdout money. No-trade clause. Screens B1–B6. | Stale "later" for tampering (dropped) and multi-team trades (#61) (M8). A2 to update (M9). Restructure-rate research before tuning. |
| 40n | What exists notes (#40) | fact brief 2026-11-21 | research | Code and docs survey for #40. | Statuses stale (L16). |
| 41 | Approval groups review | approved 2026-11-24; Media refined by #55 | management / UI | Each group reads an existing value (owner standing, buy-in's "you" line, staff ties 3/2/1, fan confidence, media from reporters' ties). Effects through one or two channels. Relationships screen with a "How you're seen" tab. | Staff mood joins when #13 is built. Suggested backlog: media access, coaching reputation. |
| 42 | Agents as people | approved 2026-11-21 | management / UI | About 120 agents as people with Negotiation and Relationships ratings. Behaviour from shared traits. Relationships per person (−100..+100, five words) that fade. Opening-ask hooks. FA shopping, steering, leaks. Holdout and trade-request odds. Agent page and list. | Real-league counts "to source". Client churn waits on #65. Planted-rumour wording (M12). |
| 42n | What exists notes (#42) | fact brief 2026-11-21 | research | Branch hash agents, talks numbers, relationship store, design decisions. | Statuses stale (L16). Real-league agent facts not in the repo. |
| 44 | GM football philosophy | approved 2026-11-21 (Q1–7; drift A7; person page → #71; label names → #70) | management | Scales seeded from the person and background (#68). Positional sliders with themes that move money (±8 %). Draft through #9 value after the pick. GM scheme leans. Labels (about 20 % Balanced). Your GM inside your policies. Slow drift. | Final label names (#70). Ruthless label vs scale word (L13). |
| 44n | What exists notes (#44) | fact brief 2026-11-21 | research | GM code, scales, labels, positional value and draft logic survey. | "Decided in #24 Q7" is inaccurate (L16). |
| 45 | Contract structure, bets, taxes, PS pay | approved 2026-11-21; A11 added 2026-11-22 (from #73) | management / UI | Offers carry full structure with quick-offer shapes. Player values parts by trait-based weights and his own belief. Incentives and escalators as contract bets. Options and offsets. Role terms. Five tax levels. PS pay as cap share. Asks anchored on comparables. Fit marks. | PS rates "to source". Incentive and poaching soak targets "to source". Role-term names until #70. Role thresholds undefined (M17). |

---
# Block 5

# Review g5 (proposals 45-notes … 81)

### Findings

#### High
**H1. #74's style label is superseded by #70 but 74 still specifies it.** 74-qb-styles.md:117 "The style label is read from tendencies only"; :159 Q3 same; :10-11 "Archetypes … so they're already the style labels"; :122 style stats "beside the label". 70-labels-and-names.md:61-65: one play style per player (#108's); "#74's separate tendency style list leaves the data". 74 has no superseded note, and its status says only "Q3's fuller list of style names goes to #70". A builder following 74 A6 would rebuild the dropped list. **Fix:** add a superseded note at 74 A6/Q3: the label is #108's play style (#70 Q1); tendencies show as words plus style stats.

**H2. #57 contradicts itself on measurables and centres.** 57-rating-ranges.md:56 "strength: the bench press reps" and :57 "jumping reach: vertical and broad jump, with his height and arms". But :84 bench is "shown only, made from strength and body weight", :83 broad jump is "shown only", and :165 "Height and arms stay out of jumping reach". Also :180 soak check "No change to today's typical starters (the centres don't move)" against :87-91 (agility, change-of-direction and vertical centres change, "Overall targets are re-tuned"). **Fix:** rewrite point 4 to match points 8 and 12. Change the soak line to "starters keep their overall after re-tuning".

**H3. #69 puts the pick-market gap on difficulty, but #51 (parked) excludes it.** 69-player-valuation-review.md:69 "its size a #51 difficulty setting"; :118 "sized by #51 difficulty". 51-difficulty.md:52-53 "Never touched by difficulty: … the trade AI's logic", :33 "Trades have no leniency dial (one trade AI)". The dial table (:37-41) has no such dial, and #51 is parked (:3). **Fix:** either add a "pick-market gap" dial to #51 (and drop the "trade AI's logic" exclusion for it), or state #69's gap as a fixed tuning value until #51 is unparked.

**H4. #63's body still specifies the features Rob cut.** Status (63-rumours.md:3) says the answers "override Parts E and F", but the remaining text still builds them: :20 "or from a person planting it"; :31 truth "**False** (planted)"; :41/:44 "Can inflate or plant … yes (AI GMs, by their Media trait)"; :99 Media approval "caught plants and caught lies"; :103-104 "**Test it** opens the call, agent or scout options"; :112 AI "test them by calling, and plant"; :120 soak "Caught plants"; :126-128 build notes "testing actions … planting with catch odds … catch odds". **Fix:** strike Parts E/F and every planting/testing mention in A, B, G, H, I, soak and build notes. Truth = True · Stale · Inflated.

**H5. #78's sub-facilities have no effects, costs or upkeep defined.** 78-facilities.md:105 "Effects as today's table" covers today's 5 types (:11-16). F1 adds about 33 sub-facilities with new jobs that have no numbers: VR room "Mental growth" (:71), Recovery suite (:68), Sports science lab "lower injury odds" (:70), Team hotel, charter and road hotels (:86-89), Loge boxes, Party deck and others. The cost curve (:17, "12 × level^1.6") is per facility; there is no rule for whether a restroom step costs the same as seating capacity. Disruption is shown "before you commit" (:156) and listed in build notes (:174), but F4 says it "works at its old level while it's built" (:112), so no disruption rule exists (the gap named at :24). **Fix:** add a per-sub-facility table (effect per step, cost scale, upkeep, build size), and either a disruption rule or remove "disruption".

#### Medium
**M1.** 49-budget-and-finance.md:173 "budget moves stay with you unless you delegate them too (#66's rule)". #66 is dropped (66-roster-control.md:3) and is about the head coach and the 53, not budgets. **Fix:** cite the delegation rule's real source (08 I2 "Who handles what") or Rob's "final say unless delegated" quote.

**M2.** 49:179-180 "the AI GM moves money by his plan (#44 philosophy, #54 plans)", 49:192 "#44 and #54 AI spending", and 78:139 "the GM's plan (#44, #54)". #54 is the user's Plan mode (54-scenarios.md:1, :26). AI plans are #80 team direction (80:45). **Fix:** replace #54 with #80.

**M3.** 78:99-102 "Each facility shows a word on a ladder … Underneath it's levels 1–5". 24-wording-standard.md:100 lists "facility level 1–5" as a Fact shown as a number, and :258 "Facilities | level 1–5 | Number". **Fix:** update #24 (facilities as a quality-style word ladder) or add a note in #78.

**M4.** 78:155 "three group cards (Stadium, Training facilities, Player amenities)" and :185 Q1 "Three groups". But F1 has a fourth group, **Player services** (:82-89). **Fix:** four cards, or fold services into a named group.

**M5.** 78:167 soak "a poor market can hold Good or better in 3 of 6". Six facilities no longer exist (3–4 groups, about 33 parts). **Fix:** restate per group or per share of sub-facilities.

**M6.** 78:91 "Team charter and road hotels move from the owner's running costs (#49) into your Facilities money", and :87 offseason travel. #49 still says travel is "the owner's, out of sight" (49:47-48) with no note. **Fix:** add the exception in 49 B1.

**M7.** 74:86-100 A4 drift is "Every off-season … capped at ±1 a season". 137-tendency-drift.md:22-24 (approved 2026-12-03) makes drift continuous, weekly, by Body/Judgement type. 74 has no superseded note. **Fix:** add the note to 74 A4.

**M8.** 48-special-teams-units.md:43-44 "A **Special teams ace** role term (#45) sits between Backup and Rotation". 45-contract-structure.md:135-136 role terms are "Star · Starter · Rotation · Backup · Bottom of roster", with no ace. **Fix:** add Special teams ace to #45 A6.

**M9.** 71-one-person-page.md:39 header "Personality label: One #24 word pair (e.g. 'Very patient · Driven')". 70:91 "person page header: personality word, or the coach or GM label for staff", which means the personality archetype list at 70:19 (Captain, Mercenary…). **Fix:** pick one and align both.

**M10.** 71:64 Media job tab "Coverage, when #55 is built". #55 is approved: the reporter page shows "beat, lean and track record" (55-reporters.md:82) and "his tie with you" (:121), and #63 puts each source's track record "on its person page (#71)" (63:108). **Fix:** define the Media tab (beat, lean, track record, recent pieces) and a track-record slot for sources.

**M11.** 55:20-21 "no ties with you, no Media tab"; :74 "Reporters hold no ties with you"; :105 Q4. Rob's answer 4 (:117-122) adds ties and media approval from ties ("Overrides the Principles' 'no ties' and Part E"), but the body text is unchanged. Status also says "Third draft". **Fix:** rewrite the Principles and Part E to the light-ties version.

**M12.** 76-draft-grades.md:36-38 slot curve = "the average measured value (#72's season value)" over 3 seasons. 69:60-62 (newer) has pick value = "expected worth of players taken at that slot" on the one worth function, and 69:47 has contract grades reading worth. These are two slot curves in two units. **Fix:** say #76's slot curve reads #69 worth (or state why hindsight stays on market-price value).

**M13.** 57:3 "Non-speed ranges added … (points 8–14) for Rob's review", yet :202-205 records Rob's research answers. The labels collide: main Q1–Q5 and research Q1–Q8 share numbers (no Q6). **Fix:** mark 8–14 approved; relabel the research questions R1–R8.

**M14.** 57:102-112 acceleration "Typical" ratings disagree with the table's own scale (:79 "10 points per 0.1 s, 1.53 = 90"): QB 1.64 → 79 not (72); RB 1.56 → 87 not (91); TE 1.61 → 82 not (79); DL 1.7 → 73 not (76); Edge 1.63 → 80 not (85). This follows from "typical stays at today's centre" (:98), so a typical player's reported split won't match his rating. **Fix:** move those centres to the drill (as agility did) or report the time from the rating.

**M15.** 69:106-107 Q5 "the fixed chart only to start a new league" contradicts design point 5 (:62-63: the fixed chart stays as "the AI trade market's price"). The post-research answers at :117-119 reuse "Q1"/"Q2" for different questions than the main Q1/Q2. **Fix:** note Q5 was changed by the research answer; label those R1/R2.

**M16.** Stale status wording:
- 54:3-5 "approved 2026-11-22 … For Rob's review … Not current until approved" and "#65 parked, #73 merged into #45" (#65 is approved 2026-12-01, 65:3).
- "Not current until approved" also remains on approved files: 65:3-4, 74:5, 81:6.
- 60:114 "from #65, now parked".

**Fix:** remove the leftovers and update the #65 references.

**M17.** Stale references to #55 and #56 as undesigned:
- 63:46 "a single league-media source until #55 makes reporters people", :47 "Players (#56, later)".
- 72-contract-grades.md:12 "#55 as people, not designed yet", :45 "one voice until #55".
- 68:56 and 71:64 "when #55 is built" (68 is closed, so Low there).

**Fix:** point them to approved #55/#56.

**M18.** 49:146 sponsor risk "a slight / some / a good chance" are not #24 ladder E (24:141 "Very unlikely · Unlikely · Possible · Likely · Very likely"). **Fix:** use ladder E words.

**M19.** 49:51-52 and :235 scouting-personnel hard cap "specifics TBD", with no owner and no number beyond the placeholder "6 college + 2 pro". **Fix:** name the item or the owner that sets it.

#### Low
- **L1.** 70:116 and :120 both say "Q3" with different content; Q4 is a "misread" but the status (:3) skips it. Fix: relabel.
- **L2.** 62-trade-logic.md:3 "approved … (all three)", but there are four questions (:155-161). Fix: "all four".
- **L3.** 72:29-30 leaves an inline open question "_Q1: grade trades here, or leave them to #62?_" after approval. 72:73 "#71's GM job tabs become Philosophy · Deals" vs 71:60 "Philosophy · Deals · Résumé".
- **L4.** 76:85 "Front-office awards (folded into #16)" vs 72:128 backlog "#77" and 119:34 "Executive of the Year (#77)". Fix: cite #77.
- **L5.** 51:57 "the hall of fame for executives (#16)". The hall is #119 (119:1). Fix: cite #119.
- **L6.** 80:62 "Players (#5 / #6 when designed)". Both are approved 2026-11-23. Fix: drop "when designed".
- **L7.** 66:86-87 and 68:90-91 "See the condensed list sent 2026-11-26". Questions and answers aren't in the file (a record gap).
- **L8.** 65:143-144 struck backlog line "feeds #73 player finances". #73 is dropped (73:3).
- **L9.** 56:3-4 "Nice to have, group 13" and "Group 7's last outward item" in the same status.
- **L10.** 47:31 "on 3rd or 4th and 1–2 and inside the 3": "and" reads as both conditions; "or" was probably meant. Point "4b" numbering.
- **L11.** 78:186-187 Q2 asks "capacity, surface and roof projects". F1 (:59-60) makes the field a league standard and roofs out. The answers override it, but the question text is stale.
- **L12.** 45-what-exists-notes.md has no note that #45 settled its gaps (e.g. :88-92 taxes 3-step vs 45:152 five levels; :112-113 PS protection conflict, settled per 58:10). Fix: add a "superseded by 45-contract-structure.md" line.
- **L13.** Questions numbered 1, 2… instead of Q1 in 49, 54, 55, 58, 60, 61, 62, 63, 72, 74, 80, 81 (house label rule).
- **L14.** 71:73 "six job lines" lists five job kinds; it's unclear what six means.
- **L15.** 69:15 draft chart "future picks × 0.85 / 0.6" vs :64-65 "draft-day × 0.6 / 0.55 as built". The two figures can't be reconciled from the proposals.
- **L16.** 48:40-41 "Playoffs all-out" is undefined (all starters only in playoffs, or always?).
- **L17.** Soak targets "to source" with no owner: 58:80-82, 65:106-113, 81:80.

### Backend state
| # | Title | Status (as stated) | Side | Establishes | Open items |
|---|---|---|---|---|---|
| 45-notes | Contract structure: what exists | facts brief 2026-11-21 | research | Code survey of contracts, PS, taxes, incentives; 9 gaps for #45 | Gaps listed (settled in #45, not marked); real figures needing research |
| 46 | Fast mode | approved 2026-11-29 | sim | Full engine for every game; time budgets 3 s/60 s/10 min; fast mode fallback/tools; dice line play dropped | Retest on 8-core PC (sim session) |
| 47 | Situational football | approved 2026-11-29 | sim / management | SY/GL packages both sides incl. jumbo; coverage by package; Run↔pass split; v1 trick list with surprise decay; pre-snap motion | Sim's build list (§7) |
| 48 | Special teams units | approved 2026-11-29 | sim / management | Five ST units on depth chart; new ST roles; core/aces valued; ST play-calling duty; HC gambles; ST all-league | Sim list; ace role term missing in #45 |
| 49 | Budget and finance | approved 2026-11-26 | management | 3 areas (Players/Staff/Facilities); owner letter; free moves; asks over ceiling; goodwill ±5 %; unspent share; 21 sponsor offers (B7) | Scout cap specifics TBD; offer economics to test |
| 51 | Difficulty | parked 2026-11-29 (last item) | management | 5 mgmt dials + presets; on-field floor, tendency-read speed; locks at setup | Whole item parked; Q1–Q5 unanswered |
| 54 | Plan mode | approved 2026-11-22 | management / UI | Plan switch, strip, Plan list, Make it real (Me/Delegate), 2 saved plans | Backlog #79, #80 created |
| 55 | Reporters | approved 2026-11-24 | management | 32 beat writers + 6 national; accuracy = leak × professionalism; bylines; three graders; light ties feed media approval; two press-conference kinds | Body not rewritten for ties |
| 56 | Players' posts | approved 2026-12-01 | management | Posts only from real events; #6 breaks as posts; small effects via existing channels; social media code line | Backlog #121, #122 |
| 57 | Rating ranges | approved 2026-11-29 (8–14 "for review") | data / sim | Speed↔40 scale; per-position typical/elite/ceiling for all physicals; drill scales; off-position arm/kick ceilings; talent link 0.2 | Sim needs new centres; research pass for non-speed measurables done? can't tell |
| 58 | Poaching and roster games | approved 2026-11-22 | management | Poach by need/value; keep window; player chooses; stashing risks; waiver claims; blocking claims guessed (fix 2026-12-02) | Real counts to source |
| 60 | Tampering | dropped 2026-11-22 | management | Record only; survives as pre-window interest word, interview permission, #83 | — |
| 61 | Multi-team trades | approved 2026-11-22 | management | Three teams max; only from blocked deals; Add/Find a third team; 0–3 a season | — |
| 62 | Trade logic pass | review plan approved 2026-11-22 | management / process | End-to-end trace, checklist, exploit probes, weakness tests, soak targets | Runs after trade code merges; re-source targets |
| 63 | Rumours | approved 2026-11-24 | management | One rumour store; truth True/Stale/Inflated; source accuracy + track record; private/public; fade; effects | No testing, no planting (body still has them) |
| 65 | Agency business | approved 2026-12-01 | management | Prospect recruiting; agent switching; poaching clients; agencies emerge; bundles | Real-league figures to source |
| 66 | Roster control | dropped 2026-11-26 | management | Record only: user has final say unless delegated | — |
| 68 | Career backgrounds | closed 2026-11-26, folded into #27 | management / data | Background = career history; league-start people get 1–3 past jobs | — |
| 69 | Player valuation review | approved 2026-12-03 | management | One worth function, one position weight (#34), money from worth, prospects/picks on worth, parity checks; AI pick market apart | Build after #34 wiring, #109, #38, #57, #76; #145; difficulty sizing (#51 parked) |
| 70 | Labels and names | approved 2026-11-30 | data / UI | One play style (#108); All-Conference/All-League; Mr. Fundamentals; Veteran leader tag; one-family-per-word test | Mr. Fundamentals only if #35 keeps the trait |
| 71 | One person page | approved 2026-11-26 | UI | Shared header, 4 shared tabs, job tabs, quick card for all | Media tab undefined; backlog #101, #102 |
| 72 | Contract grades | approved 2026-11-22 | management | Signing grades by 3 graders; season + locking whole-deal hindsight; Deals tab; feeds rep/drift | Backlog #76, #77 |
| 73 | Player finances | dropped, merged into #45 A11 (2026-11-22) | — | Record only | — |
| 74 | Tendencies and styles | approved 2026-11-22 | sim / management | 15 tendencies on 1–20; seeding as odds; game-plan dials scaled by coachability × prep; value via fit | Style label superseded (#70); drift superseded (#137); sim builds 8 unread tendencies |
| 76 | Draft grades | approved 2026-11-29 | management | Draft-night grades (3 graders, instant in draft room); slot curve; 3-year lock + career grade; redraft; scout bias report | Slot curve unit vs #69 |
| 78 | Facilities | approved 2026-11-26 | management | Groups with sub-facilities; words over levels 1–5; one step at a time; 5-year ageing; league ranking | Per-part effects/costs; backlog #104–#106 |
| 80 | Team direction | approved 2026-11-22 | management | Five directions as horizon weights only; you set yours; AI picks at review and deadline; reactions | — |
| 81 | In-season free agents | approved 2026-11-22 | management | Weekly pool (rust, ask, retire); tryouts to 50 % scouted; Emergency list; Me/Staff on every shortlist; futures by value | Counts to source; backlog #84 |

---
# Block 6

# Review group 6 (#82–#112, 24 files)

### Findings

#### High
- **H1. Finding space is still a rating in #108's role and style weights, but #89 replaced it.** 89:150 "Finding space is replaced by Coverage recognition"; 89:218 "Rob: replaces finding space". Yet 108:54 Third-down back "finding space … 3"; 108:61 Boundary "finding space, coverage recognition 2" (both at once); 108:63 Slot "finding space, catch in traffic 5"; 108:69 H-back; 108:115 Receiving fullback; 108:124 Pass catcher. #108 (11-30) postdates #89 round 4 (11-23). The positions.json build would weight a rating that no longer exists. Fix: replace each one with coverage recognition (or drop it where coverage recognition is already listed) and ask Rob to confirm the weights.
- **H2. #89's body still briefs the 3d session on finding space.** 89:42 "finding space (receivers)"; 89:56 the tier-1 row "**Finding space** | settles in the soft spot". Part E (89:94–102) is "the brief", so the old rating would be wired. Fix: rename the rows to coverage recognition and note round 4.
- **H3. #82 still describes bent injury reports, which #94 dropped.** 94:3 "there are no injury report lies"; 94:6 "drops #53"; 94:22 "No bending". But 82:10 "#53 (backlog): teams bend the published injury report" and 82:52 League tab "from the published (sometimes bent) reports". Fix: in #82, remove the #53 line and "(sometimes bent)", and point to #94.
- **H4. #112's design text contradicts its own revised Q4.** 112:21–22 "can break down through the same lapse chance … not a new one"; 112:61 "No new bust rule (as #98 Q4)". But 112:99–101 Q4 revised: "a **bust** (scheme discipline, under 75) makes him wrong". #91:26–27 relies on the revised rule. Fix: rewrite The idea and point 4 as two rolls (lapse = late, bust = wrong), and say what "under 75" means (a hard cut or a scaled chance).
- **H5. Chemistry words don't match #24.** 87:60 "words on the usual five-step ladder, plus **New**"; 87:63 "Receivers: Excellent · Offence: Poor"; 87:59 "Line: Good". #24:243 puts chemistry on ladder D (None · Low · Some · Strong · Very strong), and #24 Q1 (24:322) turns the quality ladder into letters. "Excellent" is on no ladder. Fix: choose ladder D (plus New) and update #87's examples.

#### Medium
- **M1. The hierarchy tier names disagree.** 87:117 "Team leaders · Locker room voices · Core players · Low sway" (used in 88:86 and 107:73), against 24:178 "Team leaders · Highly influential · Influential · Others". Fix: update #24's H table to #87's names.
- **M2. "The Room" against #24's "Atmosphere".** 24:325 Q4 "'Atmosphere' stays for the locker room", while 24:166 still says "renamed from 'atmosphere'". #87 Part D (87:152) and #107 (107:88, 110) call it "The Room". Fix: settle one name (Room, Atmosphere or Locker-room mood) and update #24.
- **M3. #87 is stale against later items.** 87:5–7 "Morale … still needs its own pass (see the last section)", but Part F is "approved 2026-11-23" (87:205). 87:102 "a 1–20 style slider left to #35", but #95 defines Coaching style. 87:66 chemistry moves "anticipation, play recognition and pre-snap" with no coverage recognition (89:157 "Chemistry moves coverage recognition"). 87:255 "lives in #10's practice design", but #10 is league moves and news and practice is #22. Fix: update all four.
- **M4. #89 Part D still reads as one owner per effect, but later items break that and it isn't updated.** 89:83 chemistry row lacks coverage recognition and still lists play recognition. 89:88 "**Hustle is buy-in only**", yet #90 momentum moves hustle, play recognition, anticipation, pre-snap and scheme discipline (90:94). #90 also isn't in the Part D table. Fix: add a momentum row and coverage recognition, and rephrase "buy-in only" as "the only lasting mover".
- **M5. #89's interim overall rule is unresolved.** 89:99–100 (Part E item 5) "a rating that nothing reads gives **no weight in overall** until it's wired", but 89:129 Rob "**wire them all** (no interim overall rule needed unless wiring lags)". Fix: edit Part E item 5 to match.
- **M6. #89 Part C contradicts its own appendix and later answers.** 89:70 toughness "on the field later with #32 wear" and 89:71 recovery "in-game is stamina", against 89:186 (toughness plays through in-game injury) and 89:187 "Rob: also in-game, how fast he gets energy back". 89:72 leadership "Mgmt" against 89:192 (it dampens momentum swings). Fix: update the Part C rows.
- **M7. Two QB ratings in #98 aren't on #89's list.** 98:10 and 98:90–91 "20 % + 60 % × decisions"; 98:34 trickster's rating "route running (double moves)". #89 has no "decisions" rating and splits routes by depth (89:215). Fix: name the actual ratings (progressions or coverage recognition? the deep or medium route?).
- **M8. #90 is stale on concentration.** 90:95 "concentration (drops and busts)". #91:25–27, 41–42 fixed it: concentration means late and busts belong to scheme discipline. Fix: change it to "lapses (late reactions)" and add scheme discipline busts if wanted.
- **M9. #90 gives two different fade rules.** 90:25–26 "drifts about 10 % back toward the middle each play", against 90:79 "about 3 % … up to about 18 % near the top". Fix: keep one.
- **M10. #90's level effects have no unit.** 90:81–87 "With it / against it ±1 … ±5" and 90:127 "play at −3 on the listed ratings". It isn't stated whether these are rating points, or whether the same size applies to hidden traits (concentration, penalty proneness) on the 1–20 scale. Fix: state the unit per scale.
- **M11. The big-play threshold differs.** 90:32 "Big play (pass 20–39, run 15–39)" against 110:114 "Big play | 20+ yards passing, 10+ rushing". Fix: one definition, shared with #14.
- **M12. #110 has no event for in-game injuries or momentum.** #93:53 needs "the commentary line (#110)" and #90:124 "the commentary calling the swing (#110)". 110:78–85 (event kinds) lists no injury event, and 110:422 lists them as "Not yet". Fix: add an Injury event kind (who, body area) and a momentum-level-change fact to the query.
- **M13. #95 doesn't reflect the run ↔ pass split.** The change note at 95:7–9 splits run ↔ pass into Offence and Defence, but the T1 table (95:40), T2 (95:52), T5 (95:84), T7 (95:115, 117) and Rob's answers "six coach tendencies" (95:131) treat it as one. Fix: two rows, and "seven".
- **M14. #95 still has an "Open point" that Rob answered.** 95:97–99 "Open point: GMs … Rob's call", but 95:134–135 "GMs' aggressive ↔ cautious scale is the same Aggression tendency". Fix: mark it settled.
- **M15. #95's tendency words and fog differ from #24.** 95:91–92 "Very cautious · Cautious · Balanced · Aggressive · Very aggressive" against 24:152–153 tendencies read "Strongly A · Leans A · Balanced · Leans B · Strongly B". 95:93 "your own staff show numbers", against 24:239 tendencies "Bipolar word once revealed". Fix: pick one phrasing, and say whether your own coaches' tendencies show numbers.
- **M16. #83's flagrant fouls are overridden by #91.** 83:44 "The same curve applies to … who commits flagrant fouls" (professionalism), against 91:82–83 fines "pick the player by what actually happened, not by professionalism" (dirtiness grades fouls in game). Fix: add a superseded note to #83.
- **M17. #83's soak check contradicts its curve.** 83:37–38 gives 17 → ×0.1 and 20 → ×0, "Smooth between the points", so 18 is above zero. But 83:54 says "No player at 18+ professionalism ever has a league incident". Fix: make it ×0 from 18, or loosen the check.
- **M18. Team conduct fines are defined twice.** 83:40–45 sets "team conduct 0.15 %" a player-week, on the professionalism curve. #107 (107:16–17, 111–113) has its own odds and deterrence and never cites #83's rate. Fix: #107 should state it uses #83's base rate and curve, shifted by the code's strictness.
- **M19. #88 disagrees with #87 on who reads morale.** 88:65–66 accuracy "from his position coach's Influence and the head coach's Relationships", against 87:105–106 "a coach's **Relationships** rating acts on … his read of morale". Fix: make it Relationships for both.
- **M20. #88's likelihood words aren't on ladder E.** 88:62 "'Likely to land' … 'Likely to backfire'", while #24 ladder E is Very unlikely → Very likely. The full ladder for talks is never listed. Fix: list the five steps.
- **M21. #99 has wrong cross-references.** 99:50 "(#90 leadership ties)" (#90 is momentum; ties are #5). 99:66 "Hall of Fame vote's rules for players and coaches (#27)", but #119 now covers players, coaches and executives. Fix: change them to #5 and #119.
- **M22. #109's answers don't line up with its status.** 109:3 "Q4 and Q6 revised", but 109:157–161 list Q3 twice ("Q1, Q2, Q3 … yes" and then "Q3 as revised") with Q6 plain yes. Fix: correct the status and the answers.
- **M23. #109's one-starter lists differ.** 109:80–81 "(QB, C, TE1, K, P, LS)" against 109:94 "(QB, C, K, P, LS)". Fix: one list.
- **M24. #109 has no sizes for its new terms (not fleshed out).** 109:74 "Need … worth about a tier (a few board points)", 109:81–82 "a big minus", 109:82 "mild", and 109:92 the "grows with the pick's round" minus: there are no placeholder numbers, unlike today's ×2.2 need. Fix: add placeholders.
- **M25. #97's thresholds are undefined (not fleshed out).** 97:35 "once a tendency shows enough (a few snaps)" and 97:43–44 "once he's been too predictable": there are no numbers, no ratings-to-snaps curve and no halftime size. Fix: add placeholder thresholds.
- **M26. #111's "within a step" is undefined.** 111:15 "his reads that came true within a step". It isn't stated whether a step is a letter grade, a round or a verdict step. Fix: define it per read type (college and pro).
- **M27. Toughness gets a third job in #93.** 93:27 injury chance "lowered by toughness", but #89 (89:186) gives toughness wear and playing hurt only, and #94:85 says "Toughness doesn't change" readiness. Fix: confirm with Rob, or drop it.

#### Low
- **L1.** 82:3 says "Not current until approved" and "Next in group 6b after #81", but the item is approved. Remove both.
- **L2.** 82:42 "valuing roster spots by need (#10)": #10 is news, so probably #9. 82:51 "proneness flags (#32)": proneness is a hidden trait shown only as scout notes (24:107). Reword.
- **L3.** 84:45–48 asks Q1, Q2, "Q2" again, then "Q3 out" and Q4, but Q3 and Q4 were never asked. 84:31, 35 still say "these leagues" (plural) after "just the spring league".
- **L4.** Questions are numbered "1." instead of Q1 in 82:59, 88:120, 89:105, 94:68. #89 round 2 answers "Q8" (89:132), but only Q1–Q7 were asked. 88:127: Q5 (leaders first) is answered with "shown as sentences … see A2b", which is about the approaches.
- **L5.** #89 Q6 (Trucking vs Leg drive) has no recorded answer, though #108 uses "leg drive". Record the decision. 89:32 Run defence lacks double teams after round 1 moved it there.
- **L6.** 90:126–127 worked example: the home team trails, so the ×1.15 comeback multiplier (90:66) should apply, which gives ≈ 21, not 18. 90:98 "get off" should be "get-off".
- **L7.** 91:99 "about a fifth" against the table's ×0.13 (91:60). 91:69–70 "Influence (discipline)": #87 defines Influence as the room's culture, and #107 ties strictness to coaching style.
- **L8.** 92:97 lists the backlog suggestion "Rating-effect speed" with no "→ #116" note (the status line says it is #116).
- **L9.** 93:39 "Probable to return" is not an injury-status word (24:176 Out · Doubtful · Questionable).
- **L10.** 104:35 "#O7 fan types" should be 06 O7. 104:32 "#83's votes": the annual meeting is #18.
- **L11.** 107:37 "about ×2, then ×3", but the Late row (107:26) is $5k / $10k / $20k (×4), and Conduct (107:32) has the same 1 game for the 1st and 2nd offence. 107:134 "#13 coaching styles" should be #95. 107:39, 91 "players' coach" should be "Player's coach"; 107:88 "Locker voices".
- **L12.** 108's decisions are numbered 1–8, 10–18, then 9 (108:102). 108:227 "the LB roles once decided" is stale. 108:54 still lists play recognition for the Third-down back, which end review item 6 changed.
- **L13.** 110:3–4 "On the sim's timeline (like #34)": #34 is position impact (can't tell from the proposals). 110:409 analyst word share 21 % against the research's 42–55 %, with no target set.
- **L14.** 111 has Rob's answers Q1–Q4 but no Questions section.
- **L15.** 112:116–118: the Q8 text says "hit … on X", but the answer is A. Q6 is missing from the question list.
- **L16.** 98:34 "#28's edge": #28 is practice reports (can't tell what's meant). 98:165–166 the Q4 text still says "one check-back for the defence" (answered: no limit).

### Backend state

| # | Title | Status | Side | Establishes | Open items |
|---|---|---|---|---|---|
| 82 | Injured-list choices | approved 2026-11-22 | mgmt/UI | IR only for real injuries; doctor-advised IR/active, designation timing, camp lists; four-tab Injuries and medical screen | none listed (stale #53 text, H3) |
| 83 | League office | approved 2026-11-27 (vote rule 11-30) | mgmt | One commissioner (strictness, consistency) sets rulings within ranges and the ballot; professionalism odds curve; halved base rates; offseason risk | none |
| 84 | Other leagues: spring league | approved 2026-11-28 | mgmt | One 8-team results-only spring league; growth, tape, sign-back any time; Other leagues page | none |
| 85 | Exploit and weakness pass | approved 2026-12-03 | process/mgmt tests | #62's referee + strategy bots for 10 areas; designed-edges register; ±5 % flag; #20 tiers | backlog #146 (bad-contract dump); #51 sizes edges |
| 86 | Trade history | approved 2026-12-01 | UI/mgmt | Transactions tab = existing log opened on a club, type/other-team filters; trade-screen history line; lopsided trades cost a GM tie step | none |
| 87 | Room measures | approved 2026-11-22/23 | mgmt | Morale, chemistry (pairs), buy-in (from #5 ties), voices tiers, the Room; points budgets | sim wiring → #89; mental-error odds, play complexity later; backlog: practice slider, leadership growth |
| 88 | Talks and meetings | approved 2026-11-23 | mgmt/UI | Event-driven one-on-ones (6 approaches, sentences), meetings (5 tones), leaders first, public words; wear-thin via credibility | backlog: agent conversations |
| 89 | Ratings review | approved 2026-11-23 (rounds 1–4) | sim/data | Every rating read by an owner; 22 unread placed by tier; blurred reads split; coverage recognition replaces finding space; rating-effect test | Q6 label not recorded; brief to 3d session; #91, #92, #93 spun off |
| 90 | Momentum and home-field advantage | approved 2026-11-29 | sim/mgmt | −100..+100 meter, event points, levels ±5, rating effects, leadership/resilience/consistency resist, timeout knock-back; flat home edge dropped after #46 | level cuts set in soak |
| 91 | Hidden traits review | approved 2026-11-30 | sim/mgmt | Consistency as built + coach callout; concentration = late; clutch window widened; proneness→discipline conversion; dirtiness = severity, personal fouls built | step 0 research for personal-foul rates |
| 92 | Overall formula review | approved 2026-12-01 | sim/process | Points-based group rows, four bins, same scale, #34 stays; weight changes after wiring | #116 faster test; weights wait for wiring |
| 93 | In-game injuries | approved 2026-11-29 | sim/mgmt/UI | Injury rolled on a contact in sim; mgmt rolls type/tier; pop-ups; return/aggravation rules | visuals later (Q3) |
| 94 | Injury report rework | approved 2026-11-24 | mgmt/UI | Honest doctor lines in each practice report; designations as chances; league-wide publication; opponent toggle | backlog: injury-reactive game plans, durability reputation |
| 95 | Coach tendencies | approved 2026-11-26 (split 11-29) | mgmt/sim | Aggression, Patience shared; Offence/Defence run↔pass, Tempo, Trick plays, Coaching style coach-only; seeding, drift, players carry them asleep; T8 retired-player sliders | trick plays read after #47; "Open point GMs" stale |
| 97 | Play-calling intelligence | approved 2026-11-29 | sim | In-game notebook per caller, go at seen tendency, patience pace, halftime update, breaking own tendencies, tidbits | thresholds undefined |
| 98 | Player intelligence, fakes, disguise | approved 2026-11-29 (+11-30) | sim | One fooling model; evidence-based play-action (under centre), hard/soft action; new fakes; disguise; unlimited checks; tells | none listed |
| 99 | Just hired and legacy page (#100) | approved 2026-12-01 | mgmt/UI | Black Monday start with ≥3 seats, guaranteed offer; Legacy tab with timeline, deals, drafts, rank, HoF case | backlog #119 (done) |
| 101 | Small extras (#101–103, #106) | approved 2026-12-01 | UI/mgmt | Follow any person or team; compare two staff; owner budget news; ribbon-cutting news | backlog #118 news filters |
| 104 | New stadium, relocation, season tickets (#105) | approved 2026-12-01 | mgmt | Owner-dictated stadiums by odds; AI-only relocation (3/4 vote); commissioner relocate; holder shares per fan type, renewals, waiting list | your-team relocation parked |
| 107 | Team discipline | approved 2026-12-01 | mgmt/UI | Code table per infraction with fines + benchings, per-case adjust, per-season repeats, double standard, strictness trade-off | backlog: team suspensions, fine grievances |
| 108 | Roles review (with #37) | approved 2026-11-30 | data/mgmt | New role sets (H-back, DE, Guard, MIKE/WILL/SAM, FS/SS, Pocket/Mobile QB) with full weights; style weights; card shows overall·position·style | weights tuned by #92; finding space rows (H1) |
| 109 | AI draft logic and mocks | approved 2026-11-30 | mgmt | Draft report; pick score from #34 values, need tiebreak, settled-position and just-picked minuses, tier cliffs, mocks on public info, pick reasons | minus sizes undefined |
| 110 | Play events, descriptions, booth | approved 2026-11-29; steps 1–3 + extras built | sim/UI | Event list, snap-record fields, rule-database booth with angles, scheduler, tone; ~2,021 lines built | not built: callbacks, injuries, momentum, weather, award races, voice (stage 7) |
| 111 | Scouting staff review | approved 2026-12-01 | mgmt/UI | Own-scout review table (college and pro), season-end review with director advice, record moves pay and market | none |
| 112 | Coverage actions | approved 2026-11-30 | sim | Coverage rules as data (motion, collisions, banjo…), break-and-drive for zone defenders, lapse/bust split, 3D controls | text not updated for Q4 (H4) |

---
# Block 7

# Review g7: proposals #113–#148 and BRIEF.md

All 30 files read in full. Cross-checks opened: 24-wording-standard.md, 04-tendencies-review.md, 98-player-intelligence.md, 89-ratings-review.md, 16-your-career.md, 00-implementation-order.md, 20-soak-register.md (grep only).

### Findings

#### High

**H1. Parking #138 and #139 strands at least 11 approved or proposed items.** Several of these never name #138, so the dependency is hidden.
- #138 says the plays must come first. 138:3 says "the 3d session asked for it **before** #131, #129, #130's playbook parts and #134".
- Items that name #138 or #139 as their producer:
  - #148 is built entirely on them: 148:4–5 "reading #138's plays as data and #139's defensive calls"; 148:29 "drawn from #138's play format".
  - #136 Q6 play art: 136:70 "#138 carries them as play tags".
  - #140: 140:3 "plays (#138's format)"; 140:18; 140:26; 140:63 "#139 defensive calls (option rules)".
  - #141: 141:58 "#138's and #139's checkers report against these".
  - #143: 143:45 "#139 (defensive playbooks) produce it"; 143:47 "#138 (screens) produce them".
  - #147: 147:40 "A scheme's playbook (#138, #139) also shapes".
  - 20-soak-register:666 "needs #138's plays as data".
- Items that depend on #138 without naming it:
  - #129: 129:24 "converts only if the play design marks it".
  - #131: 131:60 looks "drawn in the play"; 131:81–82 the play-action rate waits on "fuller playbooks".
  - #134: 134:15 "a cut shape on that lineman's block in the play art".
  - #135: 135:49 "each run, play-action and RPO concept is tagged".
  - #130: 130:60 G3 is a play-design feature; 130:76 motion is a playbook tag; 130:137–139 Q1 and the motion rates "wait until the playbooks have more plays".
- **Fix:** Rob decides one of two things.
  - Un-park only #138's data format and exact port (Q1–Q2, no visual tuning needed) and keep Q3's filling parked.
  - Or add "waits on #138 (parked)" to the status of every dependent above.
- Also: #148 cannot proceed while #139 is parked.

**H2. #135 Q4's "existing ratings" uses aggression, which is a tendency, and uses it against #98's meaning.**
- 135:56 "downhill bite from aggression"; 135:116 "Q4: existing ratings".
- Aggression is a tendency in 133:98–100, 137:49 and 140:36 ("the read player's **aggression** tendency"), and in 04-coachable-tendencies:8.
- 98-player-intelligence:36 says "Aggression is when he commits … not how much he bites".
- The design text at 135:55–57 still offers both choices.
- **Fix:** rewrite point 4 to the approved answer. Name what drives the downhill bite (perhaps the aggression tendency, read as commit timing per #98, or play recognition). Remove the two-ratings option.

**H3. #129 Q5 is approved but not reflected in the design.**
- 129:117: "seam, corner and dig adjustments become drawn option routes".
- The option table (129:33–47) has a "Seam read" but no corner or dig option type.
- 129:11–12 still says the adjustments "run on every play today, drawn or not (see Q5)".
- **Fix:** add a corner type (flatten or push by one-high / two-high) and a dig type (sit against two-high). Mark the "every play" line as changing.

**H4. #125 contradicts itself on Hold steady and the reset, so the build gets two different numbers.**
- 125:31 says Hold steady means "nothing changes; trusts the plan".
- The lever table (125:51–53) gives Hold steady "a quarter of the way to Win now" and picks × (1 − 0.05 × scale). 125:56 repeats the lean.
- 125:42 says the reset then becomes "Hold steady with Rebuild's horizon", which clashes with Hold steady's win-now lean.
- **Fix:**
  - Change the 125:31 row to "a small win-now lean (see table)".
  - Say that after a reset the Hold steady levers are off, or that they apply on top of the Rebuild horizon.

#### Medium

**M1. #125 uses a step that isn't on the standing ladder.**
- 125:24: "recovers to Fair".
- Owner standing is ladder C: Very low · Low · Neutral · High · Very high (24-wording-standard §2C; 24:25).
- **Fix:** "recovers to Neutral".

**M2. #125's status says one thing for you, the design another.**
- Status (125:3–4): "AI behaviour only: no new rules for you".
- 125:39–41 and Q6: "Same rule for you". That rule halves your rebuild patience under pressure.
- **Fix:** the status should note that Q6 also applies to you.

**M3. #127 still lists the Marathon lifts that Rob dropped.**
- Rob: "chemistry only" (127:43, 127:113).
- Buy-in, locker-room cohesion and mentor pairs are still bullets at 127:46–49, unstruck.
- **Fix:** strike them, or move them under "dropped".

**M4. #127 calls #116 built.**
- 127:70: "the paired-play test (#116, built in tools/tune)".
- #116 is approved and not yet built: 116:57–59 "after its current wiring list"; 00-implementation-order:27.
- **Fix:** "(#116, once built)".

**M5. #128 lets weight move outside the plan, and leaves the limits undefined.**
- 128:6 says the plan is "the only time a player's weight moves", and 128:51 fixes weight from camp.
- But 128:57–58 says "(or let himself go over the summer break)". That is a weight change outside the plan.
- 128:47–48 "never past his position's limits" has no numbers or table.
- **Fix:** either drop the summer clause or define summer drift. Add a limits table (min and max lb per position, placeholders).

**M6. #130's design was not updated to Rob's answers.**
- Rob (130:130–139) left Q1 and the motion-rate part of Q7 "for now": G1 is playbook volume, not a rate dial.
- Unchanged text:
  - Design 1 (130:50–51) still says "Fix … first".
  - Design 4 (130:57) still says "G1 → #47 (motion rate targets by scheme…)".
  - Design 5 (130:62) still says "motion … about 55–65 %".
- The 55–65 % also conflicts with #141's band (141:25, "50–62 %").
- **Fix:** mark design 1 and the motion part of 5 as on hold. Change G1 to "more motion plays (#138)". Point the motion band at #141.

**M7. Measured rates that #141 and #143 replaced are still stated without a "superseded" note.**
- Play-action edge:
  - 131:38 "+0.05 EPA";
  - 135:84 "+0.085 expected points";
  - #143 sets it at 143:21, 35: "+0.04 to +0.05".
- Play-action share: 131:37, 81 and 138:40 say "about 25 %"; 141:26 sets "20–25 %".
- Blitz rate:
  - 130:29 "about a third";
  - 139:20, 50 "32–34 %";
  - 141:27 sets "27–32 %".
- Blitz spread: 115:27 "17–70 % by team" and 139:51 "aggressive 45–55 % (a rare 65–75 %)" against 147:28 "19–37 %" (10th–90th percentile).
- Two-high share: 130:29 "63 % of passes", 135:84 "about 42 % of dropbacks", 115:27 "~40 %+".
- **Fix:** add "superseded by #141/#143" to each. Pick one two-high figure and its unit.

**M8. #133 still carries tendency text that #137 replaced.**
- 133:84–85 "00 §3 changed" against 133:167 "were reverted into #137".
- 133:80 "a tendency his position has" and the per-position table (133:93–101) against 137:98 "pick any one of his 15 tendencies" and 137:24.
- Soak check 133:139 "about 2 a year" against 137:124 "about 0.6 a year".
- 133:135 still has AI "tendency work toward their schemes' styles".
- **Fix:** collapse 133 §2 to "see #137". Delete the soak line and the AI clause.

**M9. Tendencies shown as bars with arrows break #24 and #74.**
- 137:22 "The bar on the player page moves"; 137:114 "tendency bars … with a small trend arrow"; 133:89 "the tendency's bar with an arrow".
- #24 ladder F shows tendencies as "Bipolar word once revealed" (24 §5). Rule §4.4 says a trend arrow appears "only on ladder C".
- 04-tendencies-review:13 says your players are shown "as words on two-ended scales" (#74 A1, A6).
- **Fix:** show the ladder F word, and its change as a coach's-report line. No bar and no arrow, or an explicit exception from Rob.

**M10. #132's soak check and bye rule don't match the approved design.**
- 132:74–75 soak says "final week all division games where possible", against Rob's Q3 "always" (132:44, 87).
- 132:14 says a whole division takes its bye the same week, but 132:62 lets the bye follow a team's own European swing. The two collide.
- 132:33–35 "Games past 17 … more same-place or balanced games" has no rule for which.
- **Fix:**
  - Change the soak line to "always".
  - Say which bye rule wins.
  - Define the 18th–20th game rule.

**M11. #148's question numbers don't match the text.**
- The text cites "Rob Q1, Q2, Q3, Q5, Q6, Q7" (148:16, 24, 26, 28, 31, 38, 42, 51), from Rob's scope answers.
- The Questions list has Q1–Q4 only. List Q4 (defence) is "Rob Q6" in the text (148:42). Q5 is cited twice, for favourites (26) and for controls (51).
- There is no "Rob's answers" section.
- **Fix:** add the scope answers as a "Rob's answers (2026-12-03)" section with their own labels. Renumber the open questions.

**M12. #129 has an internal contradiction and several gaps.**
- Scenario 129:84 "a choice against an inside-leveraged corner runs the out" contradicts the table at 129:38: "inside technique … go".
- The Choice cushion bands overlap: "≤ 3", "3–5" and "≥ 5" (129:37–40).
- Hitch / fade has no rule for a 1–3 yd cushion that isn't press.
- How a QB picks Confirm is undefined (129:65 names only Anticipate and Progress).
- The trust bar (129:67) has no placeholder value.
- **Fix:** correct the scenario, use half-open bands, add the Confirm trigger, add a placeholder bar.

**M13. #140 leaves the option scheme and the "running rating" undefined.**
- 140:52–53: "a spread / option scheme family" and "a college-style scheme the setup can offer". These are new schemes, which 117:71 and 123:57 keep out of scope, and no scheme proposal defines them.
- 140:28 "running rating (speed, elusiveness, carrying…)" names no rating or formula.
- **Fix:** name the scheme (or "existing Spread"). Define the run-threat number, e.g. a weighted mix of named ratings.

**M14. #123 doesn't carry the era targets that later items give it.**
- 141:63–64: "#123's scheme eras carry these as era targets, so a league started in another era plays at its own rates".
- 147:48 has eras shifting the caller table.
- But 123:21–42 defines eras only by scheme share and style, and 123:39–40 starts the league "in today's mix" only.
- **Fix:** add an "era rates" line (motion, blitz, caller table) and a start-in-another-era option to #123, or note it as added by #141 and #147.

**M15. #127 and #128 still state options that later items settled.**
- 127:61–62: "the Position battles theme adds the sharper read". The theme was renamed "1 on 1s" (127:34, 117).
- 128:35–38: "The other options still need picking (backlog #133) … today's built list … stands in". #133 was approved on 2026-12-02 with the list.
- **Fix:** rename the theme. Point 128 at #133's table.

#### Low

- **L1. #124 picks upsets without #126's rule.** 124:53 "lowest pre-game win chance". #126 (126:42, 46) uses the closing line when betting is on and #14 when it's off. **Fix:** add this to #124.
- **L2. #126 has fans reacting to the line.** 126:40 "fans react to it (#121: 'Underdogs at home again?')". #121 makes fan lines only "when a fan type's mood moves notably" (121:18–19, 27). **Fix:** tie the reaction to a mood move, or name it as an exception.
- **L3. #137's soak checks disagree.** 137:119 "about 1 point either way at most for young players" against 137:124 "about 1.4 with natural drift and coaching". 137:85 "0.15 for the level below" should name the wear step "Heavily worn" (24 §H). #137 also has no AI teams section (133:135 had one).
- **L4. #138 and #139 wording.**
  - 138:36–37 "about 60–100 plays" against Rob's "about 100" (138:78).
  - Rob said "no call sheet" (138:79, 139:3), but other files still say "call sheets": 138:51 "call sheets as data", 135:117, 136:107, 130:83.
- **L5. #131 tackle depth and a wrong reference.**
  - 131:52 says "0.35–0.45 of the QB's set depth", but the research line 131:34 gives quick drops a tackle depth of "about 0".
  - 131:88 "#130 pre-snap (protection calls)" should be #136.
- **L6. #136 and #131 list different built protections.** 136:13 "Jet, half slide, full slide, BOB, Seven, Max"; 131:13 "Jet … half slide, Seven and Max". **Fix:** make them match.
- **L7. #134 wording.**
  - 134:46 "#137 (a lineman's style)": #137 has no lineman tendency (137:32–35).
  - 134:33–34 "remember a team that cuts a lot … only through illegal ones" is garbled.
  - #134 has no "Not in scope" section.
- **L8. #119 wording.** 119:65 "Every long-serving GM is not inducted" should read "Not every…". The case words (119:37) are a 4-step likelihood scale, but #24 ladder E covers fogged events (24:140–146). **Fix:** use ladder E, or note the exception.
- **L9. #133 uses the wrong word for position proficiency.** 133:128 "about 8 weeks to Competent at linebacker" uses ladder B's scheme word, but position proficiency is a 1–100 number (24 §5).
- **L10. Numbering out of order.** 132 design goes 5, 7, 6 (132:50–64). 133 goes 5b before 5 and Q6 before Q5 (133:115–162). 129 answers have "Q4 (old)" and "Q4" (129:114–116).
- **L11. Status lines.**
  - 128:3 "approved … re-proposed the same day" is ambiguous.
  - 125 and 127 put Questions before Rob's answers.
- **L12. #147 wording.** 147:11 says #138 and #139 "set league-wide rates", but they make rates come from the books (138:42, 139:38). "Section 13" (147:9, 34) is never explained.
- **L13. #148 wording.**
  - 148:5 "'Why?' pop-up" against 148:31 "'?' pop-up". "Why?" is #24's and #30's drawer name.
  - #149 has no proposal yet, and #148 cites it at 148:56.
  - The sub prompt's "for 3 plays" has no rule.
- **L14. Titles don't match the backlog names.**
  - 135 is titled "Defensive keys and run fits"; its filename and backlog name say "linebacker keys" (131:111).
  - 129 is titled "Option routes"; the implementation order says "route conversions".
- **L15. #114's range is ambiguous.** 114:45 "TE and FB 3–4": it is unclear whether that is combined or each.
- **L16. BRIEF.md is stale.**
  - BRIEF:1 "delete after the proposals are reviewed".
  - BRIEF:42 "two digits", and the 2026-11-18 status template.
  - The rule "No real-league names: no NFL" (BRIEF:28) is broken by 131:4 "reports/NFL pass play timing.md" and by "nflverse" at 115:72 and 141:54. That may be acceptable as a licence credit, but say so.
- **L17. #132's real-league check has no owner.** 132:3–4 and 134:3–4 say "to confirm in a short check before the build", with no owner.

### Backend state

| # | Title | Status (as stated) | Side | Establishes | Open items |
|---|---|---|---|---|---|
| BRIEF | Brief for proposal writers | internal; "delete after the proposals are reviewed" | process | Format, rules and reading order for proposal writers | Delete after review; template stale (L16) |
| 113 | Play style and role fit spread check | approved 2026-12-01 | data / research | Generated-pool report on style spread, role depth (1.3–1.6×), two-role players; fix order: generator, then aging, then weights only via Rob; style change only on a margin | Runs once #108 is built; ball-hawk CB style flag |
| 114 | AI roster cuts check | approved 2026-11-30 | management | Cuts report; position ranges by odds; rookie keep for rounds 1–3 fades over years 2–3; special-teams tiebreak (coach dependent); cut-down trades; veteran timing; reasons | none |
| 115 | AI sense audit | approved 2026-12-01 | management / sim / research | 10-area sense report with targets and odd moves; fixes in the owning system; tuning goes to Rob first | none stated; the area 9 targets partly superseded by #141 and #147 |
| 116 | Faster rating-effect test | approved 2026-12-01 | sim tooling | Paired plays from a state library, per-rating play sets, EPA, adaptive length, three doses | Not built: the 3d session builds it after its wiring list, before #92's weight changes |
| 117 | Scheme supply check | approved 2026-12-01 | data / research | Per-scheme demand, three league mixes, cover ratio ≥1.2×, fit cost, price premium, draft flow; college trends | Runs with #113 once #108 is built |
| 118 | News filters | approved 2026-12-01 | UI | Ten news groups, Following filter, remembered filters, headline muting, search across news, transactions and history | none |
| 119 | Hall of Fame | approved 2026-12-01 (Q5 changed: ≤4 a year at 95 %) | management | One hall with three routes; reporters vote; 5-season eligibility, seniors route; case words; seeded from set history | Retired numbers suggested only |
| 121 | Fans' reactions feed, community work (#121, #122) | approved 2026-12-01 | management / UI | Fan-type lines as the face of mood; Monday talk radio; player community events; club programme; goodwill | none |
| 123 | Scheme eras | approved 2026-12-01 | management / UI | Detects and names eras (35 %+ share or style shift for 4+ seasons); almanac Eras page; era index; seeded eras | Era rate targets from #141 and #147 not added (M14) |
| 124 | Season in review | approved 2026-12-02 | UI / management | Tabbed page, Your team first with a team picker; sections and how each is picked; bylined blurbs | Mid-season and decade reviews suggested |
| 125 | GM hot-seat behaviour | approved 2026-12-02 | management (AI) | Pressure from standing; All in / Hold steady / Play it safe responses plus a reset; scaled valuation levers | Coach hot seat suggested; internal conflicts (H4) |
| 126 | Betting odds | approved 2026-12-02 (Q6 no) | management / UI | Fictional book using public information; spread, total, moneyline; line moves with reasons; futures beside experts; no effect on play; on/off setting | none |
| 127 | Camp theme | approved 2026-12-02 | management / sim | One team-wide theme from 10; weeks 1–4 buffs or scheme, morale or scouting effects; two-sided rating themes; position battles every camp | All numbers to be set by #116 testing (not built yet) |
| 128 | Individual offseason plans | approved 2026-12-02 (re-proposed the same day) | management | Plans set after futures signings, applied in bulk; on his own, then phases 1–3; weight ±3/6/9 lb only via the plan; check-ins | Options list from #133; weight limits undefined |
| 129 | Option routes by coverage technique | approved 2026-12-02 | sim | Options only when drawn in the play; branch table; receiver and QB read by coverage recognition; Anticipate / Confirm / Progress; trust bar | Corner and dig types missing (H3); needs #138 plays |
| 130 | Pre-snap reads review | approved 2026-12-02 (Q1 and motion rates left for now) | sim / research | Gap list G1–G10 folded into #47, #112, #98 and the rules; identifiers with honesty rates; confidence bands; motion as a playbook tag; formation checks | Q1 and motion rates wait on fuller playbooks (#138, parked) |
| 131 | Drops and offensive line sets | approved 2026-12-02 | sim | Set follows the drop; four play-action looks drawn in the play; no bonuses; ineligible-downfield foul | Play-action rate waits on fuller playbooks (#138) |
| 132 | Schedule opponent review | approved 2026-12-02 | management | 17-game rotation; time slots; division games open and close the season; flex; fairness report; European 2-game blocks; release day | Real-formula check before the build; games past 17 undefined |
| 133 | Individual training review | approved 2026-12-02 (Q2 moved to #137) | management | Small 1–3-rating options; growth shown openly; physical options grow all year; leadership trainable; shift capped at 2×; position-change stages | Leftover tendency text (M8) |
| 134 | Cut blocks on quick throws | approved 2026-12-02 | sim / rules data | Cut shape drawn in the play; rusher knocked over, staggered or hindered; rules as data; ×1.5 lower-body injury | Real rules to confirm before the build; needs #138 |
| 135 | Defensive keys and run fits | approved 2026-12-02 | sim | Front parameters; one key per defender; false keys and two-part bite; run-fit roles; rush lanes, spy; checks not rules | Q4 text not rewritten (H2); key truth rates are estimates (#141 Q5 pass) |
| 136 | Protection calls by front | approved 2026-12-02 | sim / UI | Slide size from the front; Mike-call adjustments; back's two-man read sets the hot; slide away from the first read (default on); protection view toggle; sack blame | Play art needs #138 (parked) |
| 137 | Tendency drift and training review | approved 2026-12-03 (Q4 no career limit) | management | Continuous weekly drift; body and judgement types; direction table; age table; tendency work 0.6→0.1 a year; every player has all 15 | Q6 research pass on real careers before the build |
| 138 | Play library and plays as data | **parked 2026-12-03** (was approved 2026-12-02) | sim / data | One play library; port first; ~100 plays per offensive scheme; checker; one playbook per side | Needs visual tuning; 11 dependents (H1) |
| 139 | Defensive playbooks as data | **parked 2026-12-03** (was approved 2026-12-02) | sim / data | Call = front + coverage variant + pressure; ~100 calls per scheme; coordinator dials lean inside the book | Needs visual tuning; #143, #147, #148 rely on it |
| 140 | Option offence | approved 2026-12-02 | sim | Option family as plays; QB run threat from rating plus usage; read by coverage recognition against aggression and play recognition; defence answers as toggles | Plays need #138; option scheme undefined (M13) |
| 141 | Calibrating estimates from public data | approved 2026-12-03 | research / data | Commercial-licence data rule; measured rate bands; effects as checks; trends become era targets | Published-findings pass (timings, tell honesty) next |
| 143 | Situation-adjusted effects | approved 2026-12-03 | research / data | Situation- and team-adjusted effect shapes replace #141's raw ones (play-action +0.04–0.05, motion ≈0, box −0.3/−0.55) | none |
| 147 | AI play-calling tendencies from the data | approved 2026-12-03 | sim / data | Caller table by situation in data/plays/calling.json; spread across coaches by tendencies; ±5-point checks; eras shift it | Playbook shaping depends on #138 and #139 (parked) |
| 148 | Play-selection screen (3D game) | **proposed 2026-12-03** (uncommitted) | UI (Unreal) | Diagram-first call screen; coordinator's ~3 suggestions with reasons and sub prompts; browse and filters; "?" pop-up; defence mirrored | Q1–Q4 unanswered; depends entirely on #138 and #139 (parked); #149 not written |
