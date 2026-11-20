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
