# #138 Play library and plays as data — proposal

_Status: **parked 2026-12-03** (Rob: needs visual tuning, not applicable yet); was **approved 2026-12-02** (Rob: Q1, Q2, Q4, Q5 yes; Q3 yes once the real playbook numbers are researched and confirmed with him); #141/#143/#147 notes added 2026-12-03 (proposal review). From #129–#136; the 3d session asked for it **before** #131, #129, #130's
playbook parts and #134 (Rob to confirm the order there): every one of those adds a per-play tag, and with today's
handful of plays most new systems would rarely trigger. Sim (the 3d session) and data; the management session reads
the same library. Every number is a placeholder to tune._

## What exists today
- **Two separate playbooks that don't meet:**
  - **the sim's**: 13 pass concepts (`PassConcept` in passplay.h: routes from a fixed list of 19, read orders, by the
    tight end's side) and a run book (zone, gap runs with pullers), **written in C++**;
  - **management's** (data/schemes/schemes.json): stock playbooks per scheme as **names and concept labels only**
    ("Spider 2 Y Banana", "Boot Keep"), about 50 entries in all, not linked to what the sim plays.
- Personnel shares, motion and play-action rates are **league-wide numbers in the sim's rules** (game.h), not what a
  team's playbook carries. Rob ruled motion and play-action rates come from the playbook (#130, #131).
- No play designer (04 #2: "full play designer later").

## The design
1. **One play library, as data, read by both the sim and management** (Q1): a play is a file entry with:
   - **formation and personnel** (where each player lines up; formations are their own data, shared by plays);
   - **each player's assignment:** a **route** (from the route list, with depth and break) or an **option route**
     with its branches and triggers (#129); a **block** (pass set family, a run-block scheme, a **pull** with its
     landmark, a **cut shape** #134, a chip or a release); a **protection** (slide, man, six or seven, the back's two,
     #136);
   - **motion or shift** (#130: type, who moves, snap after he sets or while he's moving);
   - **play-action look** (#131: hard, soft, boot / naked, pull with who pulls) and the fake's backfield action;
   - **the hot and sight routes** (#136), **the read order** (as the concepts carry today);
   - **a second play and its trigger** for two-play calls (#130);
   - **tags:** the keys it fakes (#135), situations (3rd and short, red zone, two-minute), the concept family, and a
     name.
   Runs, screens and RPOs use the same format (an RPO is a run with a pass branch and a read key).
2. **Port first, exactly** (Q2): the first step moves today's 13 concepts and the run book into the format and the
   sim's loader **with the same results** (the replay and hash tests unchanged). Only then do new tags start being
   used.
3. **Stock playbooks per scheme, filled to real volume** (Q3): each scheme family's stock playbook lists plays from the
   library (management's schemes.json entries become references to real plays). Size placeholder: **about 60–100
   plays per offensive scheme** (concepts × formations; real game plans carry well over 100), so that:
   - motion or a shift on about 70–85 % of plays for wide-zone schemes down to 40–50 % for tempo schemes, about 62 %
     league-wide;
   - play-action about 25 % of dropbacks, more for under-centre schemes;
   - personnel mixes, screens, RPOs and option routes at each scheme's own rates.
   The league-wide rate numbers in the sim's rules become **checks**, not inputs: the rates come from what's called.
   _Superseded by #141, #143 and #147 (2026-12-03): the motion and play-action targets above (about 62 %, about 25 %)
   are replaced by #141's bands, #143's adjusted effects and #147's spread by team and situation; see
   143-situation-adjusted-effects.md, 147-ai-calling-from-data.md and the soak register's League calibration card._
4. **How plays are called** (Q4): the play caller picks from his team's playbook by situation and game plan (#97), so
   the volume and mix are his scheme's. Custom playbooks (picking plays from the library, 04 #2) use the same lists.
5. **A playbook checker** (Q5): a tool that validates every play (positions legal, assignments complete, tags known,
   the inside gaps accounted for in every protection) and reports each playbook's rates (motion, play-action,
   personnel, RPO, option routes) against its scheme's targets; run on every change to the play data.
6. **Who writes the plays:** Claude authors them as data in generic football language (concept names like Mesh or
   Smash are common terms; no real team's terminology), and Rob reviews them through the play art (the debug view and
   Unreal draw from the same data). A visual play designer stays later (04 #2).
7. **The defence's half** is #139 (call sheets as data), in the same style.

## Soak checks
- After the port: replay and hash tests unchanged; the tuning card unchanged.
- With full playbooks: league motion and play-action inside #141's bands (superseding the old about 62 % and about
  25 %; see #143 and #147), personnel shares near today's, within each scheme's band; points and the rest of the card
  stay within targets.

## Interactions
The sim's concepts and run book (passplay, gaprun) · data/schemes · #97 play calling · #129 option routes · #130 motion
and two-play calls · #131 play-action looks · #134 cut shapes · #135 false-key tags · #136 protection · #139 call
sheets · 04 #2 custom playbooks and the later play designer · the debug view and Unreal play art.

## Questions for Rob
- **Q1.** One play library as data, read by the sim and management, a play carrying formation, assignments,
  motion, play-action look, protection, hot and sight routes, a second play and tags? _Recommend yes._
- **Q2.** Port today's concepts exactly first (same test hashes), new tags after? _Recommend yes._
- **Q3.** Stock playbooks of about 60–100 plays per offensive scheme, filled to each scheme's motion, play-action and
  personnel rates, the league-wide numbers becoming checks? _Recommend yes._
- **Q4.** Play callers pick from their own playbook (#97), custom playbooks from the same library? _Recommend yes._
- **Q5.** A playbook checker run on every change? _Recommend yes._

## Rob's answers (2026-12-02)
- **Q1, Q2, Q4, Q5** yes.
- **Q3** yes, but research real playbook data first (playbook and game-plan sizes, mix by scheme) and confirm the
  numbers with Rob before filling the playbooks.
- Backlog: an in-game play creator as a future nice to have (#142).
- **Q3, after the research** (`research_notes/Playbook size and mix/notes.md`; Rob 2026-12-02): **trimmed stock
  playbooks of about 100 plays per offensive scheme to start** (real books run to hundreds, built from about 30–40
  concepts across formations; ours starts at the trimmed size). **No weekly game-plan sheet or call sheet: one
  playbook per side**; the play caller calls straight from it by situation and the game plan's existing focus dials
  (04 #3). Scheme mixes from the research's table (pass share, play-action, RPOs, personnel by scheme) are the
  targets the checker reports against.
- **Defence (#139):** about **100 calls per defensive scheme** too, each a front + a coverage variant + a pressure,
  from about 25–30 base parts (Rob 2026-12-02).
