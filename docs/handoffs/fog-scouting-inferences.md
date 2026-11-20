# Fog and scouting rebuild — inferences

Everything the overnight build had to decide that the brief and its sources (#25, #36, #24, #28, sim-integration-notes
§3.7, 04 A4) didn't pin down. Each takes the documented recommendation or the simplest reading. Numbered F1, F2… so Rob
can answer by number. Every number is a placeholder to tune.

| # | Item | Milestone | What I did | Source |
|---|---|---|---|---|
| F1 | Staff size | FS1 | Teams keep today's staff (head coach, three coordinators, two position coaches, S&C; no QC coaches). The full position-coach staff belongs to #13; with two position coaches some group duties stay uncovered ("no position coaching for that group"), which nothing reads yet | 04 A4; staff.json teamStaff |
| F2 | Who calls the plays | FS1 | The coordinators by default; the AI gives the head coach a side when his Play-calling beats that coordinator's by 3 or more (one side at most, the bigger margin). Data `duties.hcCallsMargin` | 04 A4 "duties move, jobs stay"; §3.7 |
| F3 | AI layout of optional duties | FS1 | Re-laid each camp from scratch in `aiOrder` (OL, DL, DB, QB, WR, LB, Edge, RB, TE, film, situational, scout team): each goes to the coach with the most room who stays within capacity, position coaches first, then the side's coordinator, then the head coach of that side. Required duties stay with their default role | 04 A4 |
| F4 | Position coaches' sides | FS1 | The first position coach is offence and the second defence (the MG25 convention the practice code already uses), whatever his generated side | practice.cpp |
| F5 | Uncovered film and scout team | FS1 | Film: nobody cuts it, so the band narrowing's film term uses 0 (×0.9). Scout team: keeps the old neutral look (10) until #13 brings QC coaches, so practice tuning doesn't move | #28 §2; 04 A4 |
| F6 | Coaches' resilience | FS1 | The sim's coaches read resilience; staff already carry the nine personality traits, so the record uses that trait (not a new mind trait) | §3.7; #27 |
| F7 | Implied loads retired | FS1 | practice.json's `impliedLoad` stand-in is gone: a coordinator's load is now his real duties (calls 3 + plan 3 + practice 2 + reports 2 = 10), so a coordinator with Organisation 10+ keeps his practice reports; one below 10 is stretched and the AI moves them | #28 build notes |
| F8 | Storage | FS2 | `World::know` (team → player → three track %s, the notes found, physical, arrival band) holds only what a team has learned; floors are worked out on read, so 32 teams × 3,000 players cost nothing until scouted | #36 build notes |
| F9 | Joins | FS2 | A join (signed, drafted, traded, claimed, poached) is caught once a day by comparing his team with the one his knowledge was filed under, instead of a hook in each signing path | #25 §2, #36 §3 |
| F10 | Player types for floors | FS2 | Starter = 500+ snaps last season; established = a starter in his 4th league year or later; star = overall 85+ (a stand-in for public reputation). Rookies use the draft-round floors for football and the pro floors for character and medical | #25 §4 |
| F11 | Combine invitees | FS2 | The top 300 of the consensus board; their medical floor becomes 50 from the combine date (shared with every team) | #36 §3 |
| F12 | Start of a franchise | FS2 | Own players a year or more with their team start at 100 / 100 / 100; newer ones at the floors with your physical (medical 100) | #25 §4 "100 % after a year with you" |
| F13 | League-year fall | FS2 | Others' players fall 25 / 10 / 25 (+10 football and medical if he changed teams); your old physical no longer covers him (medical back under the 90 cap) | #36 §4 |
| F14 | Older prospects | FS2 | The potential band starts 1.3 narrower for each year he entered the league past 21, which reproduces #25's "drafted at 24, easy: 14 → 10 → 6 → 4" row | #25 §4 |
| F15 | The one-season export | FS2 | Without a franchise (league.exe's single-season reports) every team starts from the public floors by consensus rank and own players are read exactly | — |
| F16 | Exact | FS3 | A rating is exact when its half-width is 0.5 or less (it rounds to the truth) | #25 §2 |
| F17 | Offseason programme weeks | FS3 | From phase 1 to the summer break (about 10 weeks; #25's scenarios assumed 8), every rostered player who isn't hurt counts as at the facility (0.5); attendance is only recorded at the programme's end, so it isn't read | #25 §2 |
| F18 | Own players' % | FS3 | Camp +8 football / +6 character a week, the season +3 / +2 × (1 if he played, 0.6 if not), the camp-opening meeting and exit interview +10 character, and +1.5 football a week in the offseason programme (not in #36's table: a small placeholder so a spring signing isn't frozen until camp) | #36 §3 |
| F19 | The new-team +2 | FS3 | Only veterans: a drafted rookie opens at the rookie width (±10) | #25 §2 |
| F20 | Serious injury reopen | FS3 | Tiers Serious, Severe and Major reopen the injury type's primary and secondary ratings (#33's lists) to ±3; they narrow at the same weekly rate once he has exposure again. The potential band widens by 6 while he is out with one of those tiers | #25 §2, Q16 |
| F21 | Weekly shrink | FS3 | practice.json `narrowPerWeek` 0.3 → 0.2 (#25). With an average reader and no film coach (F5) that is 0.19 a full week: an 8-year veteran opening ±3 is exact about week 3 | #25 §2 |
| F22 | Data snapshot for runs | FS3 | `FMGMT_DATA_OVERRIDE` (env) points the tools at another copy of `data/`, so a long regenerate can run while the data is being edited | tooling |
