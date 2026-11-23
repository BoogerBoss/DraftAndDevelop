# #62 Trade logic: full pass — review plan

_Status: **review plan, approved by Rob 2026-11-22** (all three; offers to you come from odds, the rate is a soak
target). The last item in group 6b. #62 isn't a new design: it's an end-to-end
check of the trade code once #9, #10, #40, #44, #58, #61 and #80 are built and merged, then a tuning pass. This plan
says what to check, how, and against what, so it can run as soon as the code lands. Every number is a placeholder
to tune or to re-source when the pass runs._

## Where things stand
- **Built on `mgmt/ai-valuation` (being merged):** #9's value with fog, AI-initiated trades, draft-day pick trades,
  deadline selling, cap dumps. The 20-season soak (`docs/reports/franchise/soak-20-seasons.md`) passes its current
  bands, but its own table shows the shape is off:
  - **Player trades swing** from 45 to 96 a season (target 40–70).
  - **Pick-only trades are exactly 36 every season**, which looks like a fixed count, not a choice.
  - **Deadline deals swing** from 0 to 12.
  - **Every team under 10 % playoff odds sells** at the deadline (100 %; real sellers are most, not all).
- **Approved, not yet built:** #40's trade screens, finder, block and incoming offers; #44's GM philosophy in offers;
  #58's poaching and waiver claims; #61's three-team deals; #80's directions (the buyers and sellers); #72's grades
  of every trade; #42's agents and relationships.

## How the pass runs
1. **Trace one trade end to end** on a saved league, logging each step, for one AI-to-AI deal, one AI offer to you,
   one offer from you, one deadline deal and one draft-day pick trade (Part A).
2. **Go down the checklist** (Part B): for each piece, does it exist, does it read what it should, and does its
   output reach the next step?
3. **Run the exploit probes** (Part C) and **the weakness tests** (Part C2): offers that should fail, and kinds of
   deal that go through at a consistent gap hidden by fog.
4. **Soak against the targets** (Part D), 20 seasons, and tune.
5. **Write it up:** `docs/handoffs/trade-logic-review.md` (findings, what was tuned, what's left), and a fix list for
   the management session where the fix is more than tuning.

**Who:** the management session runs it (it owns the code); the design session writes the targets, reviews the
findings and folds any design changes into 00-systems.

## Part A: one trade, end to end
Each step should be visible in the trade's log line, so a strange trade can be explained afterwards.

| Step | What decides it | Designs |
|---|---|---|
| 1. Who's looking | direction (Win now … Blow it up), record, cap, the calendar (deadline, draft, the new league year) | #80, #40 |
| 2. What they need | the needs list: holes, depth, age curves, contracts running out, weighted by direction | #10, #11 |
| 3. Who they ask about | targets that fill a need, found through the block, trade tags, rumours, scouting knowledge (fog) | #40, #36, #63 |
| 4. Who they call | partners with that player and a matching direction (buyers call sellers), GM relationships, rivals less | #42, #44, #80 |
| 5. What they offer | a package built in their own view: picks, players, cap relief; the GM's philosophy | #9, #44 |
| 6. Does the cap work | the 4-season cap planner on both sides; a third team when salary blocks it | #40, #61 |
| 7. Does the other side accept | its own value above its bar, in its own view; counter-offers | #9, #40 |
| 8. What happens after | news and transaction log, #72's grades, players' mood (traded, left behind), relationships | #10, #72, #42 |

## Part B: the checklist
From #62's scope (00-systems backlog), one line each: what to check.

- **Needs:** a team's needs list matches its depth chart and age curve (a 33-year-old starter with no backup is a
  need); how hard it chases each need scales with direction and the season's outlook.
- **Buyers and sellers:** #80's weights drive it, with no extra rules: Win now teams buy and spend future picks,
  Blow it up teams sell prime starters, Rebuild teams keep their good young players. Not every losing team sells
  (some hold).
- **What a team asks for back:** picks, young players or cap relief by direction and need.
- **Salary:** taking on a bad contract earns a sweetener (a pick); cap-strapped buyers find a third team (#61) or
  can't do the deal.
- **Pick value:** by year (a future pick worth less) and by projected slot from the original team's strength after
  the trade; conditional picks at their real chance; quantity vs quality (two thirds aren't a first).
- **Pick-only trades:** chosen by value on draft day and around it, not a fixed count; trades up and down by GM
  philosophy (#44).
- **GM philosophy and personality** (#44): aggressive GMs trade more; draft-minded GMs hoard picks; loyal GMs keep
  their own.
- **Information:** trade tags, rumours (#63) and the block shape who calls whom; fog means AI teams sometimes
  overpay or underpay (by GM scouting).
- **Deadline day and draft day:** offers expire in hours; more deals; sellers' asks drop as the deadline nears.
- **Offers:** each AI team's weekly odds of calling anyone come from its needs, direction (#80), GM aggressiveness
  (#44) and the calendar (deadline, draft); who it calls depends on who has what it wants. No cap or quota: the
  AI-to-AI and AI-to-you rates (Part D) are soak targets for tuning those odds; AI offers to you are real offers in the AI's own view, not
  bait.
- **Rivals and division:** trades within the division rarer; repeat partners and GM relationships (#42) make deals
  easier.
- **Three-team deals** (#61): only from blocked two-team deals; all three teams ahead in their own view.
- **After the trade:** #72 grades it (staff, media, fans); traded players' mood; the old team's locker room.

## Part C: exploit probes
Scripted offers from your team that **should be refused** (or accepted only at a fair price). Each is a test that
stays in the suite.

| Probe | Should happen |
|---|---|
| Lots of junk for one star (five depth players for a top-10 player) | refused: roster spots and quality over quantity |
| Many late picks for a first | refused unless the value really adds up |
| Trade him away, then trade back for him cheaper | refused, or priced the same |
| Dump a bad contract with nothing attached | refused without a sweetener |
| Trade an injured or declining player the AI can't see clearly | sometimes works (fog), never reliably; better scouts catch it more |
| Repeat the same offer every day until one gets through | the answer doesn't change without a reason (no re-rolling) |
| Sign a free agent cheaply, flip him at once for value | priced at his real value; nothing free |
| Offers to a team with no cap room | blocked by its cap planner |
| Ask for a team's young core while it's rebuilding | very expensive (their weights value him highly) |

## Part C2: weakness tests (Rob 2026-11-22)
Exploit probes catch trades that should never work. **Weakness tests catch the quieter kind:** trades that always go
through at about 75–85 % or 110–125 % of true value, which look believable one at a time (fog, a difference in
opinion) but are really a consistent gap in the logic.

**The idea: fog and opinion add noise, not a lean.** A team's scouting error averages out to zero across many
players; an opinion difference leans only where a GM's philosophy or direction says it should. A logic gap leans the
same way for a whole group of trades (older players, back-loaded contracts, second-round picks, two-for-one deals).
So the tests look at **groups of trades**, not single deals.

1. **A neutral referee.** Every trade is valued three ways: its **true value** (true ratings, a neutral GM, Retool
   weights, no fog); **each team's own view** (what it decided on); and **its view with the fog removed** (its own
   weights and philosophy, true ratings). That splits any gap into **fog** (own view minus fog-removed), **opinion**
   (fog-removed minus true) and **what's left: the logic**. Across any group, fog and logic should average about
   zero; opinion may lean only where philosophy or direction explains it.
2. **A clean-room league.** Fog off, every GM neutral, every team on Retool. Any trade that goes through below about
   100 % of true value (beyond the acceptance bar) is a pure logic gap. Then add fog back alone, then opinion alone:
   each should widen the spread without moving the average.
3. **Acceptance curves.** Offer each kind of deal at 70 % to 130 % of true value and find where acceptance crosses
   50 %. In a fair league it's just above 100 % for every kind. Groups to sweep:
   - **Player:** position (backups, specialists, the backup QB), age (30+, rookies), injured or recently injured,
     declining, coming off a big season.
   - **Contract:** expiring, long and cheap, rookie deals, big dead money, back-loaded, guarantees still to come.
   - **Picks:** future years (is the discount too steep or too shallow?), rounds, conditional picks, during the draft
     vs before it.
   - **Package shape:** 2-for-1, 3-for-1, player plus pick, picks only.
   - **Situation:** the deadline vs the offseason, cap-strapped partners, each pair of directions (#80), division
     rivals, **you vs an AI team** (your offers must be judged exactly the same).
4. **Buy-and-sell round trips.** Buy a player and at once try to sell him elsewhere, over thousands of players. Fog
   should make the profit random and slightly negative after the bar. A group that reliably profits is a gap; real
   opinion differences (a Rebuild team paying more for youth) should be modest and explained by the weights.
5. **An exploit bot.** A scripted GM takes the most profitable accepted trade it can find each week for 10 seasons.
   Compare its roster's true value with a good honest GM's; if it pulls far ahead, group its trades and the gaps
   show.
6. **Same mistake, many teams.** One team misjudging a group is its fog or philosophy (fine); every team misjudging
   it is the logic.

**Flag** (placeholder): a group whose logic part averages beyond ±5 % over enough trades to be sure. Each flagged
group becomes a fix and a permanent test. The 75–85 % and 110–125 % bands are the ones most likely to hide.

## Part D: soak targets
Sourced from recent real seasons where marked; the rest are placeholders. **Re-source all of them when the pass runs.**

| Check | Target |
|---|---|
| Player trades a season (incl. deadline deals) | 40–70, steady season to season (not 45 one year, 96 the next) |
| All trades, pick-only included | about 90 |
| Pick-only trades | vary by season, mostly on draft day |
| Deadline-week trades | about 6–12 a season |
| Blockbusters (a top-10 player at his position, or a first-round pick, moving) | about 3–8 a season |
| Stars traded (top-5 at his position) | 0–3 a season |
| Share of trades with players vs picks only | to source |
| Teams under 10 % playoff odds that sell | most, not all (50–90 %) |
| Trades within the division | rarer than chance |
| Three-team deals | 0–3 a season (#61) |
| Directions | 0–3 Win now, 0–3 Blow it up a season (#80) |
| Deadline flow | mostly from Rebuild and Blow it up teams to Win now and Contending teams (#80) |
| AI offers to you (an outcome of each AI team's odds of calling, not a rule) | about 1–2 a week in season, more at the deadline and the draft; more for a team with what others need |
| Lopsided trades (one side's true value gain far above the other's) | rare, and explained by fog |

## Questions for Rob
1. **Run #62 as this review plan** once the trade code is merged, with the management session doing the work and me
   reviewing? **Approved.**
2. **AI offers to you:** from each AI team's own odds of calling (need, direction, GM, calendar), with about 1–2 a
   week in season, more around the deadline and the draft, as the soak target to tune against (Rob: odds, not a
   rule)? **Approved.**
3. **Exploit probes as permanent tests**, so a later change can't reopen them? **Approved.**
4. ~~Weakness tests?~~ **Added (Rob 2026-11-22):** Part C2. Other pressure points beyond trades are backlog #85.

## Suggested backlog items
- **Trade history between teams** (**added as backlog #86**, Rob 2026-11-22)**:** a team page view of every trade between your team and another, with #72's
  grades, so you can see which GMs have fleeced you (feeds #42's relationships). Small; group 13 or with #72.
