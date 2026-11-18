# Topics 1–2 review: Rob's decisions (2026-11-17)

Rob reviewed `topics-1-2-review.md` (MG15R). These are his answers. The design docs on `main` are
updated (02-people, 03-building-the-roster, 01-league-and-world); this note says what the build must do.

**For the build session:** finish MG18, then do the items marked **MG18D** as one small milestone
(commit `MG18D: review decisions`) before MG19. Items marked with a later milestone go into that one.
Log each in the inference log as a *design decision*, not an inference.

## Top 10 inferences

| # | Inference | Rob's decision | Build work | When |
|---|---|---|---|---|
| 1 | Potential is a hard ceiling | **Change to a soft ceiling.** Natural growth stops at potential; invested growth (practice focus, training, coaching, playing time, work ethic) can go past it with steep diminishing returns, up to a hard overshoot limit (default +3), only for young players (full before the area's peak age, gone by its peak end). A user who invests should always see *some* movement. Spec: 02-people.md, "Soft ceiling" | Development code + `development.json` keys (limit, cost curve, age window, source weights); soak check that 90+ share and mean drift stay in range; practice focus hook for Topic 4 (MG25 wires the user's focus) | **MG18D** (MG25 connects practice focus) |
| 2 | Headline overall = best role | **Keep.** Show position, best role and its overall; overall at every other role one click away | Player tab / card: list all role overalls (if not already) | **MG18D** |
| 3 | Positional draft value | **Keep for now, but Rob needs example players to tune it.** Plus **GM traits shift the per-group values slightly** (e.g. a run-first GM: RB 0 or −1 instead of −2) — this is the "positional values" scale in 03 B9 | (a) A **draft-value tuning page** (viewer tab + `draft-value.md`): for a few classes, example prospects per group with overall, potential, group shift, final value, board rank, and where the same player would rank with each shift ±2. (b) GM positional-value traits as data, used by AI boards | (a) **MG18D**; (b) **MG19** (AI drafting) and **MG22** (GM philosophies) |
| 4 | Fog: poor scouts confidently wrong | Keep | — | — |
| 5 | Personality labels + full preferences | Keep | — | — |
| 6 | Retirement formula | Keep | — | — |
| 7 | Byes by division | **Keep for now — Rob's scheduling choice, to revisit later** (01 Q3b) | None | — |
| 8 | Stage-4 eight-team league | Fine | — | — |
| 9 | What Classic / Modern pro contain | Keep | — | — |
| 10 | League sliders | Keep | — | — |

## Other points

| Item | Rob's decision | Build work | When |
|---|---|---|---|
| QB peak (29.5 in the soak) | **Move QB overall peak to 30–32.** All positions' ages still need a tuning pass — note them as placeholders | `positions.json` QB ages; soak table shows QB peak in 30–32; add a "tuning needed" note to the development report | **MG18D** |
| Retirement report | **Split** real retirements from unsigned players leaving the league | Separate counts / ages in `development.md` and the viewer | **MG18D** |
| Potential band narrowing | **By accrued seasons (years of service), not snaps** — easier to tune | Fog band minimum width loosens with age + accrued seasons (data); MG16 already tracks accrued seasons | **MG18D** |
| Name lists | **Expand now** to the design target (~2,000 first / ~5,000 last, weighted to a realistic pro-football mix; international pools larger too) | `data/players/names/names.json`; keep the real-name blocklist and the surname-position block working; test that no generated full name is on the blocklist | **MG18D** |
| College names | **Real-name check run** (results: `docs/research/college-name-check.md` on main). Rename every clash with the suggested replacement; borderline ones at your judgement, logged | `colleges.json` | **MG18D** (once that file exists on main; otherwise at MG19) |
| Class-strength swings | Already sent: per-group strength rolls (02-people, prospect types) | — | MG19 |
| League drift / aging | Watch at MG23 once contracts and FA exist | — | MG23 |

## Role shifts in draft value (Rob, 2026-11-17)

Rob: slot receivers are valued like boundary ones; the shift needs to be finer than the position group.
**Draft value gets a second, smaller shift per role**, added to the group shift. A prospect's draft value
uses his **best role after shifts** (max over his graded roles of role value + role shift), so a receiver
who is just as good outside is valued as a boundary receiver. Starting defaults below (Rob adjusted S, C and HB on 2026-11-17; to be tuned by Rob
in the viewer); they are data in `positions.json` next to `draftValueShift`.

| Group | Role shifts (added to the group shift) |
|---|---|
| WR | Boundary 0 · **Slot −2** · Gadget −4 |
| CB | Outside 0 · **Nickel −2** |
| OL | **LT +2** · RT +1 · C −1 · LG −1 · RG −1 |
| DL | DT 0 · LDE 0 · RDE 0 · **NT −2** |
| Edge | Edge 0 · OLB 0 · Rush specialist −2 |
| LB | MIKE 0 · WILL 0 · SAM −1 · Sub linebacker −2 |
| S | Single high −1 · Two high −1 · Box −1 · Big nickel −1 (Rob: safeties are low value in general) |
| TE | Flex 0 · Inline −1 |
| RB | HB −1 · Third-down back −2 · Goal-line back −3 |
| QB, FB, ST | none (K / P / LS keep the specialist shift) |

Build: role shifts in data; boards, verdicts, AI drafting and trade value use them; the Draft value
tuning tab shows the role used and its shift, and the live what-if has an input per role as well as per
group (copyable JSON includes both). GM positional-value traits stay per group.
